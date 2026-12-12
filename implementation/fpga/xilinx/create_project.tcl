# Create a Vivado project for the Auriga SoC.
#
#   vivado -mode batch -source create_project.tcl -tclargs <part-number> ?project-directory?
#
# The RTL comes from hw/auriga/auriga_sim.f: the technology-independent design with
# behavioral memory arrays, which Vivado infers as block RAM. No pad ring or SRAM
# macro is involved. The top is auriga_soc, whose ports are plain signals; a board
# wrapper and constraints must assign the physical pins.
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

# Expand a filelist: one path per line, `#` comments, `-F <list>` includes, paths
# relative to the file that names them.
proc read_filelist {path} {
    set dir [file dirname $path]
    set files {}
    set handle [open $path r]
    foreach line [split [read $handle] "\n"] {
        set line [string trim $line]
        if {$line eq "" || [string index $line 0] eq "#"} {
            continue
        }
        if {[string match "-F*" $line]} {
            set nested [file normalize [file join $dir [string trim [string range $line 2 end]]]]
            lappend files {*}[read_filelist $nested]
        } else {
            lappend files [file normalize [file join $dir $line]]
        }
    }
    close $handle
    return $files
}

create_project auriga_fpga $project_dir -part $part_number

foreach source [read_filelist [file join $repo_root hw auriga auriga_sim.f]] {
    add_files -norecurse $source
    set_property file_type SystemVerilog [get_files $source]
}

add_files -fileset constrs_1 -norecurse \
    [file join $script_dir constraints clock.xdc]
set_property top auriga_soc [current_fileset]
update_compile_order -fileset sources_1
