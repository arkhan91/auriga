(* blackbox *)
module sky130_ef_io__gpiov2_pad_wrapped (
    input OUT,
    input OE_N,
    input HLD_H_N,
    input ENABLE_H,
    input ENABLE_INP_H,
    input ENABLE_VDDA_H,
    input ENABLE_VSWITCH_H,
    input ENABLE_VDDIO,
    input INP_DIS,
    input IB_MODE_SEL,
    input VTRIP_SEL,
    input SLOW,
    input HLD_OVR,
    input ANALOG_EN,
    input ANALOG_SEL,
    input ANALOG_POL,
    input [2:0] DM,
    inout PAD,
    inout PAD_A_NOESD_H,
    inout PAD_A_ESD_0_H,
    inout PAD_A_ESD_1_H,
    inout AMUXBUS_A,
    inout AMUXBUS_B,
    inout VSSA,
    inout VDDA,
    inout VSWITCH,
    inout VDDIO_Q,
    inout VCCHIB,
    inout VDDIO,
    inout VCCD,
    inout VSSIO,
    inout VSSD,
    inout VSSIO_Q,
    output IN,
    output IN_H,
    output TIE_HI_ESD,
    output TIE_LO_ESD
);
endmodule

(* blackbox *)
module sky130_ef_io__vdda_hvc_clamped_pad (
    inout AMUXBUS_A, AMUXBUS_B, VSSA, VDDA, VDDA_PAD, VSWITCH,
    VDDIO_Q, VCCHIB, VDDIO, VCCD, VSSIO, VSSD, VSSIO_Q
);
endmodule

(* blackbox *)
module sky130_ef_io__vssa_hvc_clamped_pad (
    inout AMUXBUS_A, AMUXBUS_B, VSSA, VSSA_PAD, VDDA, VSWITCH,
    VDDIO_Q, VCCHIB, VDDIO, VCCD, VSSIO, VSSD, VSSIO_Q
);
endmodule

(* blackbox *)
module sky130_ef_io__vccd_lvc_clamped_pad (
    inout AMUXBUS_A, AMUXBUS_B, VSSA, VDDA, VSWITCH,
    VDDIO_Q, VCCHIB, VDDIO, VCCD, VCCD_PAD, VSSIO, VSSD, VSSIO_Q
);
endmodule

(* blackbox *)
module sky130_ef_io__vssd_lvc_clamped_pad (
    inout AMUXBUS_A, AMUXBUS_B, VSSA, VDDA, VSWITCH,
    VDDIO_Q, VCCHIB, VDDIO, VCCD, VSSIO, VSSD_PAD, VSSD, VSSIO_Q
);
endmodule

(* blackbox *)
module sky130_ef_io__vddio_hvc_clamped_pad (
    inout AMUXBUS_A, AMUXBUS_B, VSSA, VDDA, VSWITCH,
    VDDIO_Q, VCCHIB, VDDIO, VDDIO_PAD, VCCD, VSSIO, VSSD, VSSIO_Q
);
endmodule

(* blackbox *)
module sky130_ef_io__vssio_hvc_clamped_pad (
    inout AMUXBUS_A, AMUXBUS_B, VSSA, VDDA, VSWITCH,
    VDDIO_Q, VCCHIB, VDDIO, VCCD, VSSIO, VSSIO_PAD, VSSD, VSSIO_Q
);
endmodule
