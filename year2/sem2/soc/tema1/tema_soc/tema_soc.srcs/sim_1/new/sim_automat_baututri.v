`timescale 1ns / 1ps
//////////////////////////////////////////////////////////////////////////////////
// Company: 
// Engineer: 
// 
// Create Date: 04/04/2024 06:25:49 PM
// Design Name: 
// Module Name: sim_automat_baututri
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


module sim_automat_baututri();
    reg b1, b2, b3, in1, in2, clk, rst;
    wire o1, o2, o3, o4, o5;
    // state este doar pt debugging pentru a putea vedea vizibil starea in care ne aflam cand simulam (va fi in hexadecimal)
    wire [0:5] state;
    
    automat_bauturi ab(b1, b2, b3, in1, in2, clk, rst, o1, o2, o3, o4, o5, state);
    
    always #5 clk = ~clk;  
    
    // Nu tinem butoanele apasate mai mult decat pana perioada de ceas se actualizeaza iar la 1 (10 ns)
    initial begin
        b1 = 0; b2 = 0; b3 = 0; in1 = 0; in2 = 0; clk = 1;
        rst = 1;
        
        #100 rst = 0;
        // adaugam 10 lei
        b3 = 1;
        #10 b3 = 0;
        // cerem produsul
        in1 = 1;
        #10 in1 = 0;
        // mai adaugam 5 lei (acum vom avea 10-5.5+5 = 9.5 lei in aparat)
        b2 = 1;
        #10 b2 = 0;
        // mai incercam sa adaugam 10 lei ca sa vedem ca nu ne lasa mai mult de 15
        // vom primi 1 pe o5 (si fiindca banii nu vor fi primiti in aparat vor ramane tot 9.5 lei)
        b3 = 1;
        #10 b3 = 0;
        // avand 9.5 lei in aparat mai cerem odata produsul
        in1 = 1;
        #10 in1= 0;
        // neau ramas 4 lei in aparat si vom cere restul (ne va da de 8 ori 50 bani , adica in 8 perioade de ceas o1 va fi 1)
        in2 = 1;
        #10 in2 = 0;


        #70 rst = 1; // am asteptat 10+70 ns ca sa ne dea restul de data trecuta nu va reactiona pana nu va da restul complet
        #50 rst = 0;
        // Acum adaugam 10 lei in aparat
        b3 = 1;
        #10 b3 = 0;
        // Cerem restu din 10 lei ca sa vedem ca ne comisioneaza cu 1 leu
        // Ne va da odata 5 lei si de 8 ori cate 50 bani adica in total 9 lei inapoi pentru ca nea comisionat cu 1 leu
        in2 = 1;
        #10 in2 = 0;
        // dupa ce termina de ne dat restul (10 ns pt 5 lei + 80ns pt 8*50 bani) punem iar 5 lei in aparat
        #80 b2 = 1;
        #10 b2 = 0;
        // cerem produsul neavand destui bani ca sa vedem ca ne afieaza o4 = 1, si nu ne da produsul
        in1 = 1;
        #10 in1 = 0;
        // mai adaugam 50 bani ca sa ne ajunga sa cumparam produsul
        b1 = 1;
        #10 b1 = 0;
        // cerem produsul acum avand exact suma 5,5
        in1 = 1;
        #10 in1 = 0;
    end
endmodule
