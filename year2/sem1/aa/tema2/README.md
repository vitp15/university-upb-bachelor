# CSAT <= CNFSAT
> In this homework i make a program that perform reduction from CSAT to CNFSAT. I made this in C programing language.
> In my project I have a main.c file where all actions are executed (reading from file, reduction writing in output).
>
> For storing all data i have a list.h where i have a structure that i use and a list.c with all functions that help 
> me to perform actions that i need (alocating memory , free recursivly all memory, add a new element to list or to 
> subelements etc).
> My strucct Node contain this elements:  
> > - char type;  
> > Can be 0, 1 ,2 or 3  
> > 0 indicates that in this structure is stored a concret input value  
> > 1 indicates that this structure is a negation gate  
> > 2 indicates that structure is a AND gate  
> > 3 indicates that structure is a OR gate  
> > - struct node *next;
> > - struct node *prev;
> > - void *info;  
> > Can be a value that indicates input (if type is 0)  
> > Or another struct Node (inputs of the current struct gate: can be another gates or structs with value)
> 
> For first step I need to reduce problem from CSAT to SAT. This i make in **to_sat.c** file. In function **toSat** i read 
> data from input file i save in a vector of Nodes each data from a concret output to his index in this vector, then 
> with function **treeFromOutput** combine all outputs in a final tree.
>
> In second step we need to reduce problem from SAT to CNFSAT and to write in output file data as needed. First we perform 
> negation with **negate** function to remain negations only on variables (not on gates). Then with **subExpressOrrs** 
> divide Orrs in gates with only 2 inputs, for example (E1 v E2 v E3 v E4) will become (E1 v (E2 v (E3 v E4))), for AND we 
> dont make this because this is not needed, and program will execute more operations. After that with **satToCnfSat** 
> perform reduction to CNFSAT. Make this recursivly replacing all orrs (at final they will remain only on lasts levels). 
> For example E1 v E2 will become (E1 v E3) ^ (E2 v -E3). At this moment we have complete the reduction and can 
> write in output file. Then checker will use cadical and out output file to get the final result.
>
> In list.c file we also have a function that can be used to print tree in a lisible mode. This can be used for testing to 
> see how tree looks at a different moments. For example tree  
> (1 V 2 V 3 V (4 ^ 5 ^ (6 v 7) ^ 8)) will pe printed as:
>
> OR: 1 2 3  
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;AND: 4 5  
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;OR: 6 7  
> &nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;&nbsp;8
> 