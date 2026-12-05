# Auriga DMA

[`../rtl/tlul_dma.sv`](../rtl/tlul_dma.sv) implements a TileLink-UL memory-to-memory DMA master with a
TileLink-UL register interface. The transfer contract and register map are
defined in [`TLUL_DMA_SPEC.md`](TLUL_DMA_SPEC.md).

The controller performs word-aligned copies. Software writes SRC, DST, and
LENGTH, then writes CTRL.START. STATUS reports busy/done/error and CTRL can
enable a level interrupt. The DMA is independently attached to the fabric as
one master for memory transactions and one device for control-register
transactions.

In `auriga_tlul_soc`, connect `tlul_dma.dma_host_o` to one
`dma_host_i[]` entry and the matching `dma_host_o[]` response to
`tlul_dma.dma_device_i`. Connect one `device_host_o[]` entry to
`tlul_dma.control_host_i` and `tlul_dma.control_device_o` back to the matching
`device_host_i[]` entry. Reserve a non-overlapping device address window for
the control registers. The generator example in
`hw/interconnects/tilelink/examples/auriga_custom_soc.json` shows the DMA
registered as both a bus master and a control device.

Run the standalone regression with:

```sh
make -C hw/dma/verilator_tb test
```
