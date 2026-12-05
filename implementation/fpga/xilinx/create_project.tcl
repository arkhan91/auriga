if {![llength $argv]} {
    error "Usage: vivado -mode batch -source create_project.tcl -tclargs <part-number> ?project-directory?"
}

set part_number [lindex $argv 0]
set script_dir [file dirname [file normalize [info script]]]
set repo_root [file normalize [file join $script_dir .. .. ..]]
if {[llength $argv] > 1} {
    set project_dir [file normalize [lindex $argv 1]]
} else {
    set project_dir [file join $script_dir build auriga_fpga]
}

create_project auriga_fpga $project_dir -part $part_number

set rtl_sources [list \
    [file join $repo_root hw interconnects tilelink rtl tlul_pkg.sv] \
    [file join $repo_root hw core rtl core_pkg.sv] \
    [file join $repo_root hw core rtl core_regfile.sv] \
    [file join $repo_root hw core rtl alu.sv] \
    [file join $repo_root hw core rtl core_decoder_rv32m.sv] \
    [file join $repo_root hw core rtl core_execution.sv] \
    [file join $repo_root hw core rtl core_fetch.sv] \
    [file join $repo_root hw core rtl core_mem.sv] \
    [file join $repo_root hw core rtl core_writeback.sv] \
    [file join $repo_root hw core rtl forwarding_unit.sv] \
    [file join $repo_root hw core rtl hazard_detection_unit.sv] \
    [file join $repo_root hw core rtl mul_div_unit.sv] \
    [file join $repo_root hw core rtl csr_unit.sv] \
    [file join $repo_root hw core rtl core.sv] \
    [file join $repo_root hw interconnects tilelink rtl tlul_core_bridge.sv] \
    [file join $repo_root hw interconnects tilelink rtl tlul_interconnect.sv] \
    [file join $repo_root hw memory cache rtl tlul_cache.sv] \
    [file join $repo_root hw debug jtag rtl riscv_debug_tap.sv] \
    [file join $repo_root hw debug jtag rtl riscv_debug_module.sv] \
    [file join $repo_root hw debug jtag rtl auriga_jtag_debug.sv] \
    [file join $repo_root hw memory ram rtl tlul_ram.sv] \
    [file join $repo_root hw memory ram rtl tlul_rom.sv] \
    [file join $repo_root hw memory tcm rtl tlul_tcm.sv] \
    [file join $repo_root hw peripherals gpio rtl gpio.sv] \
    [file join $repo_root hw peripherals timer rtl timer.sv] \
    [file join $repo_root hw peripherals uart rtl uart_tlul.sv] \
    [file join $repo_root hw peripherals spi rtl spi_master_tlul.sv] \
    [file join $repo_root hw dma rtl tlul_dma.sv] \
    [file join $repo_root hw system rtl auriga_cru.sv] \
    [file join $repo_root hw system rtl auriga_tlul_soc.sv] \
    [file join $repo_root hw auriga rtl auriga_soc_wrapper.sv] \
]

foreach source $rtl_sources {
    add_files -norecurse $source
    set_property file_type SystemVerilog [get_files $source]
}

add_files -fileset constrs_1 -norecurse \
    [file join $script_dir constraints clock.xdc]
set_property top auriga_soc_wrapper [current_fileset]
update_compile_order -fileset sources_1
