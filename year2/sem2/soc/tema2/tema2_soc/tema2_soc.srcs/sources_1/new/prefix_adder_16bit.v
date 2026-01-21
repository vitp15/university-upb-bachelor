`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 05/19/2024 03:20:46 PM
// Design Name: 
// Module Name: prefix_adder_16bit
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

module prefix_adder_16bit (
    input [15:0] A,
    input [15:0] B,
    input Cin,         // Input carry-in
    output reg [15:0] S,   // Sum output
    output Cout        // Carry out
);

    wire [15:0] G, P;  // Generate and Propagate signals
    reg [15:0] C;      // Carry signals
    integer i;

    // Generate and Propagate signals for each bit
    assign G = A & B;
    assign P = A ^ B;

    // Combinational logic to calculate carries and sum
    always @(*) begin
        // Initial carry-in
        C[0] = Cin;

        // Calculate carries for each stage
        for (i = 1; i < 16; i = i + 1) begin
            C[i] = G[i-1] | (P[i-1] & C[i-1]);
        end

        // Calculate the sum
        for (i = 0; i < 16; i = i + 1) begin
            S[i] = P[i] ^ C[i];
        end
    end

    // Final carry-out
    assign Cout = G[15] | (P[15] & C[15]);

endmodule
