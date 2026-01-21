//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2023 Advanced Micro Devices, Inc. All Rights Reserved.
//--------------------------------------------------------------------------------
//Tool Version: Vivado v.2023.2 (win64) Build 4029153 Fri Oct 13 20:14:34 MDT 2023
//Date        : Fri Apr  5 10:18:50 2024
//Host        : Laptop running 64-bit major release  (build 9200)
//Command     : generate_target design_1.bd
//Design      : design_1
//Purpose     : IP block netlist
//--------------------------------------------------------------------------------
`timescale 1 ps / 1 ps

(* CORE_GENERATION_INFO = "design_1,IP_Integrator,{x_ipVendor=xilinx.com,x_ipLibrary=BlockDiagram,x_ipName=design_1,x_ipVersion=1.00.a,x_ipLanguage=VERILOG,numBlks=1,numReposBlks=1,numNonXlnxBlks=0,numHierBlks=0,maxHierDepth=0,numSysgenBlks=0,numHlsBlks=0,numHdlrefBlks=1,numPkgbdBlks=0,bdsource=USER,synth_mode=Hierarchical}" *) (* HW_HANDOFF = "design_1.hwdef" *) 
module design_1
   (b1,
    b2,
    b3,
    clk,
    in1,
    in2,
    o1,
    o2,
    o3,
    o4,
    o5,
    rst,
    state);
  input b1;
  input b2;
  input b3;
  (* X_INTERFACE_INFO = "xilinx.com:signal:clock:1.0 CLK.CLK CLK" *) (* X_INTERFACE_PARAMETER = "XIL_INTERFACENAME CLK.CLK, ASSOCIATED_RESET rst, CLK_DOMAIN design_1_clk_0, FREQ_HZ 100000000, FREQ_TOLERANCE_HZ 0, INSERT_VIP 0, PHASE 0.0" *) input clk;
  input in1;
  input in2;
  output o1;
  output o2;
  output o3;
  output o4;
  output o5;
  (* X_INTERFACE_INFO = "xilinx.com:signal:reset:1.0 RST.RST RST" *) (* X_INTERFACE_PARAMETER = "XIL_INTERFACENAME RST.RST, INSERT_VIP 0, POLARITY ACTIVE_LOW" *) input rst;
  output [5:0]state;

  wire automat_bauturi_0_o1;
  wire automat_bauturi_0_o2;
  wire automat_bauturi_0_o3;
  wire automat_bauturi_0_o4;
  wire automat_bauturi_0_o5;
  wire [5:0]automat_bauturi_0_state;
  wire b1_0_1;
  wire b2_0_1;
  wire b3_0_1;
  wire clk_0_1;
  wire in1_0_1;
  wire in2_0_1;
  wire rst_0_1;

  assign b1_0_1 = b1;
  assign b2_0_1 = b2;
  assign b3_0_1 = b3;
  assign clk_0_1 = clk;
  assign in1_0_1 = in1;
  assign in2_0_1 = in2;
  assign o1 = automat_bauturi_0_o1;
  assign o2 = automat_bauturi_0_o2;
  assign o3 = automat_bauturi_0_o3;
  assign o4 = automat_bauturi_0_o4;
  assign o5 = automat_bauturi_0_o5;
  assign rst_0_1 = rst;
  assign state[5:0] = automat_bauturi_0_state;
  design_1_automat_bauturi_0_0 automat_bauturi
       (.b1(b1_0_1),
        .b2(b2_0_1),
        .b3(b3_0_1),
        .clk(clk_0_1),
        .in1(in1_0_1),
        .in2(in2_0_1),
        .o1(automat_bauturi_0_o1),
        .o2(automat_bauturi_0_o2),
        .o3(automat_bauturi_0_o3),
        .o4(automat_bauturi_0_o4),
        .o5(automat_bauturi_0_o5),
        .rst(rst_0_1),
        .state(automat_bauturi_0_state));
endmodule
