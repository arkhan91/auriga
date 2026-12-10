#!/usr/bin/env python3
"""Print register map and field descriptions from a generated *_regs.json file."""

import argparse
import json
from pathlib import Path


def main() -> None:
    parser = argparse.ArgumentParser()
    parser.add_argument("regs_json", type=Path)
    parser.add_argument("--reg", help="Filter to a single register name (case-insensitive)")
    args = parser.parse_args()

    spec = json.loads(args.regs_json.read_text())
    print(f"Peripheral: {spec['peripheral']} — {spec.get('description', '')}")
    for r in spec["registers"]:
        if args.reg and r["name"].lower() != args.reg.lower():
            continue
        print(f"  {r['offset']}  {r['name']:10s} [{r['access']}] reset={r['reset']} : {r.get('description', '')}")
        for f in r.get("fields", []):
            print(f"      bits {f['bits']:5s}  {f['name']:10s} [{f['access']}] : {f.get('description', '')}")


if __name__ == "__main__":
    main()