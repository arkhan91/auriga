---
name: auriga-soc-integration
description: [SoC-level] Compose Auriga RTL subsystems into a configurable SoC or wrapper, define global hosts/devices, address maps, reset/clock topology, interrupts, DMA, firmware boot, pads, and system verification.
---

# auriga-soc-integration

## Scope

Use this skill for changes above the isolated module boundary:

- `auriga_tlul_soc` composition.
- `auriga_soc_wrapper` instantiation and address mapping.
- TileLink host/device inventories and external master/device ports.
- CRU reset/clock policy and JTAG/system reset integration.
- DMA, cache, memory, interrupt, and core data-flow interactions.
- ASIC wrapper, pin mux, power-pad, or package integration.
- Firmware boot and end-to-end system verification.

Use module-level skills for a single peripheral or datapath change. Use this
skill when the change affects how modules interact or how the global system is
configured.

## Required workflow

### 1. Establish the system contract

Inspect the current top-level RTL, wrapper instantiation, TileLink package,
address map documentation, implementation constraints, and system testbench.

Record:

- Clock domains and reset domains.
- Host/master inventory and unique source requirements.
- Internal and external device inventory.
- Base/mask address rules and overlap behavior.
- Core instruction/data/cache paths.
- DMA ownership and cache-coherence policy.
- Interrupt/error routing.
- JTAG/debug cross-domain behavior.
- Wrapper pins/pads and alternate functions.
- Firmware boot image and memory initialization.

### 2. Compose the hierarchy

Prefer explicit wrapper and top responsibilities:

```text
system top
├── core and core bridge
├── optional cache
├── TileLink fabric
├── internal CRU/debug/system blocks
├── external host/device ports
└── wrapper-specific memories/peripherals/pads
```

The configurable SoC top should own policy and parameterized composition.
The wrapper should own concrete address windows and instantiated peripheral
connections. The ASIC wrapper should only add physical pad/package behavior.

Do not hide address-map policy inside individual modules.

### 3. Verify routing and map consistency

Check:

- Fabric device arrays and base/mask arrays use the same indices.
- Internal CRU/device slots do not overlap external device windows.
- Every external host and device is connected once.
- Dummy or unused array entries are legal and cannot receive traffic.
- `NUM_HOSTS`, `NUM_DEVICES`, and DMA parameter relationships remain valid.
- Reset inputs reach all clocked state in the intended domain.
- One master or peripheral reset does not accidentally reset the interconnect.
- JTAG TCK and system clock cross only through explicitly defined CDC logic.
- Cache, DMA, and shared memory ownership are not silently incoherent.

TileLink integration must preserve ready-valid behavior, source uniqueness,
response routing, denied-address behavior, and one-outstanding policy unless
the fabric is intentionally changed.

### 4. Integrate clock/reset

Document externally supplied clocks, asynchronous assertion, synchronous
deassertion, software reset pulses, and peripheral reset/enable behavior.

Never gate a system or peripheral clock with ordinary RTL. `clock_enable` is a
control request unless the repository also provides and verifies a
technology-specific clock gate.

For JTAG or implementation clock domains, state synchronization and timing
requirements. Do not represent a PLL, oscillator, pad ring, or package as
verified RTL without the relevant macro, simulation, constraints, and signoff.

### 5. Verify end to end

Test in layers:

- Module-level regression for changed blocks.
- Fabric/address-routing regression.
- CRU/reset regression.
- Wrapper smoke test with firmware/memories/peripherals.
- DMA and cache interaction, if DMA/cache behavior changed.
- Debug and interrupt scenarios, if routing changed.
- ASIC or FPGA wrapper build only for the relevant implementation target.

Use exact repository targets:

```sh
make -C hw/memory/verilator_tb test
make -C hw/peripherals/verilator_tb test
make -C hw/system/verilator_tb test
make -C hw/dma/verilator_tb test
```

Add or use wrapper-specific targets such as system smoke, CRU, JTAG, or ASIC
lint/simulation only from existing Makefiles.

### 6. Document system behavior

Update:

- SoC integration guide or system README.
- Wrapper README/pin map.
- Address-map documentation.
- Clock/reset specification.
- Verification guide and exact commands.
- Implementation constraints if topology or pins change.

Keep implemented behavior separate from proposals and from unverified
electrical/physical assumptions.

## Review checklist

- [ ] Every block is connected to the intended host/device slot.
- [ ] Address windows and masks match RTL.
- [ ] Internal reserved windows do not overlap external devices.
- [ ] Reset assertions and releases reach the intended domains.
- [ ] Clock topology is not implemented with illegal RTL gating.
- [ ] Cache/DMA ownership is coherent or explicitly software-managed.
- [ ] Interrupt and denied-access outputs are routed intentionally.
- [ ] Wrapper pins/pads match documentation.
- [ ] Firmware boot and wrapper smoke tests cover changed integration.
- [ ] Verification evidence distinguishes RTL simulation from physical signoff.

## Gotchas

- Do not fix a SoC routing issue by changing only a peripheral module.
- Do not assume a fabric with one outstanding request provides parallel throughput.
- Do not claim cache coherence from the presence of a cache and DMA.
- Do not represent package pins or supply pads as electrical signoff.
- Do not duplicate the address map in many files without a source of truth.
