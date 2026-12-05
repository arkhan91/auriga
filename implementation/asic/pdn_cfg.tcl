# Auriga uses LibreLane's maintained Sky130 PDN implementation.
#
# Keep this project hook deliberately thin. The common implementation owns
# voltage-domain creation, secondary supply nets, core-ring ordering, rails,
# macro grids, and the OpenROAD-version-specific PDN API. Duplicating it here
# caused the project flow to diverge from the LibreLane/OpenROAD combination
# used for GDS generation.
source $::env(SCRIPTS_DIR)/openroad/common/pdn_cfg.tcl
