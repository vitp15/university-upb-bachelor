`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 04/04/2024 03:01:33 PM
// Design Name: 
// Module Name: automat_bauturi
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


module automat_bauturi(b1, b2, b3, in1, in2, clk, rst, o1, o2, o3, o4, o5, state);
    // b1 - adauga 50 bani
    // b2 - adauga 5 lei
    // b3 - adauga 10 lei
    // in1 - cere produsul
    // in2 - cere restul
    input b1, b2, b3, in1, in2, clk, rst;
    // o1 - intoarce rest 50 bani
    // o2 - intoarce rest 5 lei
    // o3 - elibereaza un produs
    // o4 - insuficienti bani pentru a cumpara produsul, sau pentru a primi rest (0 adaugati in automat)
    // o5 - limita de bani atinsa (15 lei) nu mai primim alti bani
    // state - doar pentru a vedea in simulare starea in care ne aflam (in hexadecimal)
    output o1, o2, o3, o4, o5, state;
    // primele 30 de stari corespund la cati bani sunt in automat
    // numarul starii = bani * 2, (ca sa nu fie stare 0.5)
    // urmatoarele 10 stari sunt cele in care se ofera restul
    // 30 < numarul starii <= 48 = bani_rest * 2 + 30;
    // 41 rest 10
    reg [5:0] state, nxtState = 0;
    reg o1, o2, o3, o4, o5;
    
always @ (negedge rst) begin
    nxtState = 0;
    o1 <= 0; o2 <= 0; o3 <= 0; o4 <= 0; o5 <= 0;
end

// decomentati aceasta linie de cod daca doriti sa puteti numara mai usor de cate ori se da restul
//always @ (negedge clk) begin
//    o1 = 0; o2 = 0; o3 = 0; o4 = 0; o5 = 0;
//end

always @ (posedge clk) begin
    state = nxtState;
    o1 = 0; o2 = 0; o3 = 0; o4 = 0; o5 = 0;
    case(state)
    0: begin
       if (b1)
        nxtState = state + 1;
       else if (b2)
        nxtState = state + 10;
       else if (b3)
        nxtState = state + 20;
       else if (in1 || in2)
        o4 = 1; // insuficienti bani pt a cumpara sau a scoate rest
       end
    1: begin
       if (b1)
        nxtState = state + 1;
       else if (b2)
        nxtState = state + 10;
       else if (b3)
        nxtState = state + 20;
       else if (in1)
        o4 = 1;
       else if (in2) begin
        o1 = 1;
        nxtState = 0;
       end
      end
    2, 3, 4, 5, 6, 7, 8, 9: begin
       if (b1)
        nxtState = state + 1;
       else if (b2)
        nxtState = state + 10;
       else if (b3)
        nxtState = state + 20;
       else if (in1)
        o4 = 1;
       else if (in2) begin
        o1 = 1;
        nxtState = state + 29;
       end
      end
    10: begin
       if (b1)
        nxtState = state + 1;
       else if (b2)
        nxtState = state + 10;
       else if (b3)
        nxtState = state + 20;
       else if (in1)
        o4 = 1;
       else if (in2) begin
        o2 = 1;
        nxtState = 0;
       end
      end
    11, 12, 13, 14, 15, 16, 17, 18, 19, 20: begin
       if (b1)
        nxtState = state + 1;
       else if (b2)
        nxtState = state + 10;
       else if (b3)
        o5 = 1;
       else if (in1) begin
        o3 = 1;
        nxtState = state - 11;
        end
       else if (in2) begin
        o2 = 1;  // am oferit 5 lei rest
        if (state == 20)
            nxtState = state + 18;
        else
            nxtState = state + 20;
       end
      end
    21, 22, 23, 24, 25, 26, 27, 28, 29, 30: begin
       if (b1)
        if (state == 30)
            o5 = 1;
        else
            nxtState = state + 1;
       else if (b2 || b3)
        o5 = 1;
       else if (in1) begin
        o3 = 1;
        nxtState = state - 11;
        end
       else if (in2) begin
        o2 = 1;  // am oferit 5 lei rest
        nxtState = state + 18; // comision 1 leu pentru ca cere rest din peste 10 lei
       end
      end
    31 : begin
        o1 = 1;
        nxtState = 0;
        end
    32, 33, 34, 35, 36, 37, 38, 39: begin
        o1 = 1;
        nxtState = state - 1;
        end
    40: begin
        o2 = 1;
        nxtState = 0;
        end
    41, 42, 43, 44, 45, 46, 47, 48: begin
        o2 = 1;
        nxtState = state - 10;
        end
    default: begin
        nxtState = state;
    end
    endcase
end
endmodule
