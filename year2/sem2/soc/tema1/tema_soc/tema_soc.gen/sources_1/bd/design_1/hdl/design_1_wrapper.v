//Copyright 1986-2022 Xilinx, Inc. All Rights Reserved.
//Copyright 2022-2023 Advanced Micro Devices, Inc. All Rights Reserved.
//--------------------------------------------------------------------------------
//Tool Version: Vivado v.2023.2 (win64) Build 4029153 Fri Oct 13 20:14:34 MDT 2023
//Date        : Fri Apr  5 10:18:50 2024
//Host        : Laptop running 64-bit major release  (build 9200)
//Command     : generate_target design_1_wrapper.bd
//Design      : design_1_wrapper
//Purpose     : IP block netlist
//--------------------------------------------------------------------------------
`timescale 1 ps / 1 ps

module design_1_wrapper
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
  input clk;
  input in1;
  input in2;
  output o1;
  output o2;
  output o3;
  output o4;
  output o5;
  input rst;
  output [5:0]state;

  wire b1;
  wire b2;
  wire b3;
  wire clk;
  wire in1;
  wire in2;
  wire o1;
  wire o2;
  wire o3;
  wire o4;
  wire o5;
  wire rst;
  wire [5:0]state;

  design_1 design_1_i
       (.b1(b1),
        .b2(b2),
        .b3(b3),
        .clk(clk),
        .in1(in1),
        .in2(in2),
        .o1(o1),
        .o2(o2),
        .o3(o3),
        .o4(o4),
        .o5(o5),
        .rst(rst),
        .state(state));
endmodule
