# Power connectivity is handled by LibreLane's standard set_global_connections
# pass.  Do not add per-filler or per-corner registrations here: OpenROAD's
# current command rejects the legacy add_global_connection -cells path that is
# selected when those synthetic pad instances are registered manually.

# The bundled OpenROAD build exposes connect_by_abutment, but its implementation
# still calls the removed add_global_connection -cells form.  Pad signals are
# already connected by the synthesized netlist; power pins are registered above.
# Leave the abutment pass empty so the rest of the pad/PDN flow can use the
# current OpenROAD global-connection API.
rename connect_by_abutment auriga_connect_by_abutment_openroad
proc connect_by_abutment {} {
    # The configured bus-slice fillers carry six separate supply rails. LibreLane's generic
    # standard-cell hookup assigns every matching pin to the primary core rail,
    # which shorts the domains and breaks PSM connectivity. Override only the
    # generated ring fillers with their documented rail mapping before the
    # physical abutment pass validates/propagates the ring connections.
    add_global_connection -net vssa  -inst_pattern {^IO_FILL_.*} -pin_pattern {^VSSA$}     -ground
    add_global_connection -net vdda  -inst_pattern {^IO_FILL_.*} -pin_pattern {^VDDA$}     -power
    add_global_connection -net vddio -inst_pattern {^IO_FILL_.*} -pin_pattern {^(VDDIO|VDDIO_Q|VSWITCH)$} -power
    add_global_connection -net vssio -inst_pattern {^IO_FILL_.*} -pin_pattern {^(VSSIO|VSSIO_Q)$} -ground
    add_global_connection -net VPWR  -inst_pattern {^IO_FILL_.*} -pin_pattern {^(VCCD|VCCHIB)$} -power
    add_global_connection -net VGND  -inst_pattern {^IO_FILL_.*} -pin_pattern {^VSSD$}     -ground
    global_connect -force -verbose
    auriga_connect_by_abutment_openroad
}

rename place_pad auriga_place_pad_original
proc place_pad {args} {
    set row_index [lsearch -exact $args -row]
    set row [lindex $args [expr {$row_index + 1}]]
    set master_index [lsearch -exact $args -master]
    if {$master_index < 0} {
        auriga_place_pad_original {*}$args
        return
    }
    set inst_name [lindex $args [expr {$master_index - 1}]]
    set master_name [lindex $args [expr {$master_index + 1}]]

    auriga_place_pad_original {*}$args

    if {$master_name ne "sky130_ef_io__gpiov2_pad_wrapped"} {
        return
    }

    set inst [[ord::get_db_block] findInst $inst_name]
    set location [$inst getLocation]
    set x [lindex $location 0]
    set y [lindex $location 1]
    set offset [ord::microns_to_dbu 13.0]
    switch -- $row {
        IO_NORTH { incr y $offset }
        IO_SOUTH { incr y [expr {-$offset}] }
        IO_EAST { incr x $offset }
        IO_WEST { incr x [expr {-$offset}] }
        default { error "Unexpected I/O pad row: $row" }
    }
    $inst setPlacementStatus PLACED
    $inst setLocation $x $y
    $inst setPlacementStatus FIRM
}

source $::env(SCRIPTS_DIR)/openroad/common/pad_cfg.tcl
