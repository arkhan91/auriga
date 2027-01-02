"""Load and validate reggen register specifications (`*_regs.json`).

Every tool in this directory reads specs through `load()`, so a spec is checked
against `reggen.schema.json` and the semantic rules below before anything is
emitted. All problems are reported together.
"""

from __future__ import annotations

import json
import re
from dataclasses import dataclass
from pathlib import Path
from typing import Any

SCHEMA_PATH = Path(__file__).with_name("reggen.schema.json")

# Register access -> field accesses it may contain.
FIELD_ACCESS = {
    "RO": {"RO"},
    "WO": {"WO"},
    "RW": {"RO", "RW", "WO", "W1C", "W1S"},
    "W1C": {"RO", "W1C"},
    "W1S": {"RO", "W1S"},
}


class RegSpecError(ValueError):
    """Raised with every problem found in a register specification."""

    def __init__(self, source: str, errors: list[str]) -> None:
        self.errors = errors
        super().__init__("\n".join(f"{source}: {error}" for error in errors))


def canonical(access: str) -> str:
    """RW1C (readable, write-one-to-clear) is the same behaviour as W1C."""
    return "W1C" if access == "RW1C" else access


@dataclass(frozen=True)
class Field:
    name: str
    lsb: int
    msb: int
    access: str
    reset: int
    description: str = ""

    @property
    def width(self) -> int:
        return self.msb - self.lsb + 1

    @property
    def mask(self) -> int:
        return ((1 << self.width) - 1) << self.lsb

    @property
    def kind(self) -> str:
        return canonical(self.access)

    @property
    def bits(self) -> str:
        return f"{self.msb}:{self.lsb}" if self.msb != self.lsb else str(self.lsb)


@dataclass(frozen=True)
class Register:
    name: str
    offset: int
    access: str
    reset: int
    description: str = ""
    count: int = 1
    stride: int = 4
    fields: tuple[Field, ...] = ()

    @property
    def kind(self) -> str:
        return canonical(self.access)

    @property
    def offsets(self) -> list[int]:
        return [self.offset + index * self.stride for index in range(self.count)]

    def hw_fields(self) -> tuple[Field, ...]:
        """The declared fields, or one 32-bit DATA field for a register without any."""
        return self.fields or (Field("DATA", 0, 31, self.access, self.reset),)


@dataclass(frozen=True)
class Peripheral:
    name: str
    description: str
    registers: tuple[Register, ...]
    reg_width: int = 32


def _type_ok(value: Any, name: str) -> bool:
    if name == "integer":
        return isinstance(value, int) and not isinstance(value, bool)
    return isinstance(value, {"object": dict, "array": list, "string": str}[name])


def check_schema(value: Any, schema: dict, root: dict, where: str, errors: list[str]) -> None:
    """Validate against the subset of JSON Schema used by reggen.schema.json."""
    if "$ref" in schema:
        schema = root["definitions"][schema["$ref"].rsplit("/", 1)[1]]
    types = schema.get("type")
    if types:
        types = types if isinstance(types, list) else [types]
        if not any(_type_ok(value, name) for name in types):
            errors.append(f"{where}: expected {' or '.join(types)}, got {json.dumps(value)}")
            return
    if "enum" in schema and value not in schema["enum"]:
        errors.append(f"{where}: {json.dumps(value)} is not one of {', '.join(map(str, schema['enum']))}")
    if "pattern" in schema and isinstance(value, str) and not re.search(schema["pattern"], value):
        errors.append(f"{where}: {json.dumps(value)} does not match {schema['pattern']}")
    if _type_ok(value, "integer"):
        if value < schema.get("minimum", value):
            errors.append(f"{where}: {value} is below {schema['minimum']}")
        if value > schema.get("maximum", value):
            errors.append(f"{where}: {value} is above {schema['maximum']}")
    if isinstance(value, dict):
        for key in schema.get("required", []):
            if key not in value:
                errors.append(f"{where}: missing '{key}'")
        properties = schema.get("properties", {})
        for key, item in value.items():
            if key in properties:
                check_schema(item, properties[key], root, f"{where}.{key}", errors)
            elif schema.get("additionalProperties") is False:
                errors.append(f"{where}: unknown property '{key}'")
    if isinstance(value, list):
        if len(value) < schema.get("minItems", 0):
            errors.append(f"{where}: needs at least {schema['minItems']} item(s)")
        if "items" in schema:
            for index, item in enumerate(value):
                label = item.get("name", index) if isinstance(item, dict) else index
                check_schema(item, schema["items"], root, f"{where}[{label}]", errors)


def parse_number(value: int | str) -> int:
    if isinstance(value, int):
        return value
    return int(value, 16) if value[:2].lower() == "0x" else int(value, 10)


def _parse_register(data: dict, errors: list[str]) -> Register:
    name = data["name"]
    where = f"register {name}"
    access = data["access"]
    offset = parse_number(data["offset"])
    count = data.get("count", 1)
    stride = data.get("stride", 4)
    reset = parse_number(data.get("reset", 0))
    if offset % 4:
        errors.append(f"{where}: offset {offset:#x} is not 4-byte aligned")
    if stride % 4:
        errors.append(f"{where}: stride {stride} is not a multiple of 4")
    if "stride" in data and count == 1:
        errors.append(f"{where}: stride is only meaningful with count > 1")
    if offset + (count - 1) * stride > 0xFFFF_FFFC:
        errors.append(f"{where}: extends beyond the 32-bit address space")
    if reset >> 32:
        errors.append(f"{where}: reset does not fit in 32 bits")

    fields: list[Field] = []
    used = 0
    names: set[str] = set()
    for item in data.get("fields", []):
        label = f"{where}.{item['name']}"
        parts = [int(part) for part in item["bits"].split(":")]
        msb, lsb = parts[0], parts[-1]
        if msb < lsb or msb > 31:
            errors.append(f"{label}: bits '{item['bits']}' must be msb:lsb within 31:0")
            continue
        field_access = item["access"]
        if canonical(field_access) not in FIELD_ACCESS[canonical(access)]:
            errors.append(f"{label}: access {field_access} is not allowed in a {access} register")
        width = msb - lsb + 1
        mask = ((1 << width) - 1) << lsb
        if used & mask:
            errors.append(f"{label}: bits {item['bits']} overlap another field")
        used |= mask
        if item["name"].upper() in names:
            errors.append(f"{label}: duplicate field name")
        names.add(item["name"].upper())
        from_register = (reset & mask) >> lsb
        value = parse_number(item["reset"]) if "reset" in item else from_register
        if value >> width:
            errors.append(f"{label}: reset {value:#x} does not fit in {width} bit(s)")
        elif "reset" in item and "reset" in data and value != from_register:
            errors.append(
                f"{label}: reset {value:#x} disagrees with the register reset ({from_register:#x} in these bits)"
            )
        fields.append(Field(item["name"], lsb, msb, field_access, value, item.get("description", "")))

    if fields:
        if "reset" not in data:
            reset = 0
            for field in fields:
                reset |= (field.reset << field.lsb) & field.mask
        elif reset & ~used:
            errors.append(f"{where}: reset sets bits {reset & ~used:#010x} outside every field")
        required = canonical(access)
        if required in ("W1C", "W1S") and not any(field.kind == required for field in fields):
            errors.append(f"{where}: a {access} register needs at least one {access} field")

    return Register(name, offset, access, reset, data.get("description", ""), count, stride, tuple(fields))


def _check_collisions(registers: list[Register], errors: list[str]) -> None:
    names: set[str] = set()
    owners: dict[int, str] = {}
    members: dict[str, str] = {}
    for reg in registers:
        if reg.name.upper() in names:
            errors.append(f"register {reg.name}: duplicate register name")
        names.add(reg.name.upper())
        for offset in reg.offsets:
            if offset in owners:
                errors.append(f"register {reg.name}: offset {offset:#x} is already used by {owners[offset]}")
                break
            owners[offset] = reg.name
        for field in reg.hw_fields():
            base = f"{reg.name}_{field.name}".lower()
            for member in (base, f"{base}_qe", f"{base}_set", f"{base}_clr"):
                if member in members:
                    errors.append(
                        f"register {reg.name}: generated name '{member}' collides with register {members[member]}"
                    )
                    break
                members[member] = reg.name


def parse(data: Any, source: str = "spec") -> Peripheral:
    """Validate a decoded specification and return its model."""
    errors: list[str] = []
    schema = json.loads(SCHEMA_PATH.read_text(encoding="utf-8"))
    check_schema(data, schema, schema, "spec", errors)
    if errors:
        raise RegSpecError(source, errors)
    registers = [_parse_register(item, errors) for item in data["registers"]]
    _check_collisions(registers, errors)
    if errors:
        raise RegSpecError(source, errors)
    return Peripheral(data["peripheral"], data.get("description", ""), tuple(registers))


def _reject_duplicate_keys(pairs: list[tuple[str, Any]]) -> dict:
    result = dict(pairs)
    if len(result) != len(pairs):
        keys = [key for key, _ in pairs]
        raise ValueError(f"duplicate JSON key '{next(k for k in keys if keys.count(k) > 1)}'")
    return result


def read_json(path: Path) -> Any:
    try:
        return json.loads(Path(path).read_text(encoding="utf-8"), object_pairs_hook=_reject_duplicate_keys)
    except (OSError, ValueError) as error:
        raise RegSpecError(str(path), [str(error)]) from error


def load(path: Path) -> Peripheral:
    return parse(read_json(path), str(path))
