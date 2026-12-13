// SPDX-License-Identifier: Apache-2.0
// Copyright (c) 2026 arkhan91
package tlul_pkg;
    localparam logic [2:0] TL_A_PUT_FULL    = 3'b000;
    localparam logic [2:0] TL_A_PUT_PARTIAL = 3'b001;
    localparam logic [2:0] TL_A_GET         = 3'b100;

    localparam logic [2:0] TL_D_ACCESS_ACK      = 3'b000;
    localparam logic [2:0] TL_D_ACCESS_ACK_DATA = 3'b001;

    typedef struct packed {
        logic [2:0]  opcode;
        logic [1:0]  param;
        logic [1:0]  size;
        logic [3:0]  source;
        logic [31:0] address;
        logic [3:0]  mask;
        logic [31:0] data;
        logic        corrupt;
    } tl_a_chan_t;

    typedef struct packed {
        logic [2:0]  opcode;
        logic [1:0]  param;
        logic [1:0]  size;
        logic [3:0]  source;
        logic        sink;
        logic        denied;
        logic [31:0] data;
        logic        corrupt;
    } tl_d_chan_t;

    typedef struct packed {
        logic       a_valid;
        tl_a_chan_t a;
        logic       d_ready;
    } tl_h2d_t;

    typedef struct packed {
        logic       a_ready;
        logic       d_valid;
        tl_d_chan_t d;
    } tl_d2h_t;
endpackage
