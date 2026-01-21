`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 05/19/2024 03:34:57 PM
// Design Name: 
// Module Name: sim
// Project Name: 
// Target Devices: 
// Tool Versions: 
// Description: 
// 
// Dependencies: 
// 
// Revision:
// Revision 0.01 - File Created
// Additional Comments:
// 
//////////////////////////////////////////////////////////////////////////////////


module sim();
    reg [15:0] A;
    reg [15:0] B;
    reg Cin;

    wire [15:0] S;
    wire Cout;

    prefix_adder_16bit uut (
        .A(A), 
        .B(B), 
        .Cin(Cin), 
        .S(S), 
        .Cout(Cout)
    );

    initial begin
        A = 145;
        B = 56732;
        Cin = 0;
        #100 A = 16'hFFFF;
        B = 1;
        Cin = 0;
        #100 A = 20984;
        B = 32456;
    end
endmodule
