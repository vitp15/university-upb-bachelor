/* Plămădeală Vadim - 314CBa */
#include "functions.h"

#define MAX 21
#define FIVE 5
#define SIX 6
#define SEVEN 7
#define N12 12
#define N13 13
#define N14 14
#define N15 15
#define N16 16
#define N17 17

int main() {
    /* open file tema1.in and tema1.out to read/write data from/in them */
    FILE *in = fopen("tema1.in", "rt");
    FILE *out = fopen("tema1.out", "wt");
    /* create banda with that we will work */
    Banda banda = createBanda();
    Stiva undo = NULL, redo = NULL;
    CoadaInstructions instructions = NULL;
    char *instruction = calloc(MAX, sizeof(char));
    int n = 0;
    /* read number of instructions */
    fscanf(in, "%d ", &n);
    /* read and execute all n instructions */
    for (int i = 0; i < n; i++) {
        fgets(instruction, MAX, in);
        removeWhiteSpace(instruction);
        /* Instrucions have id to be easy to detect them , 
        all ids and for that instruction they are, is written in README */
        if (!strcmp(instruction, "MOVE_LEFT")) {
            addInstruction(&instructions, 0, 0);
        } else if (!strcmp(instruction, "MOVE_RIGHT")) {
            addInstruction(&instructions, 1, 0);
        } else if (!strncmp(instruction, "MOVE_LEFT_CHAR ", N15)
                    && strlen(instruction) == N16) {
            addInstruction(&instructions, 2,
                    instruction[strlen(instruction) - 1]);
        } else if (!strncmp(instruction, "MOVE_RIGHT_CHAR ", N16)
                    && strlen(instruction) == N17) {
            addInstruction(&instructions, 3,
                    instruction[strlen(instruction) - 1]);
        } else if (!strncmp(instruction, "INSERT_LEFT ", N12)
                    && strlen(instruction) == N13) {
            addInstruction(&instructions, 4,
                    instruction[strlen(instruction) - 1]);
        } else if (!strncmp(instruction, "INSERT_RIGHT ", N13)
                    && strlen(instruction) == N14) {
            addInstruction(&instructions, FIVE,
                    instruction[strlen(instruction) - 1]);
        } else if (!strncmp(instruction, "WRITE ", SIX)
                    && strlen(instruction) == SEVEN) {
            addInstruction(&instructions, SIX,
                    instruction[strlen(instruction) - 1]);
        } else if (!strcmp(instruction, "EXECUTE")) {
            if (instructions) {
                int res = execute(banda, &instructions, &undo, &redo, out);
                // if (!res) {
                //     fprintf(out, "ERROR\n");
                // }
            }
        } else if (!strcmp(instruction, "SHOW_CURRENT")) {
            fprintf(out, "%c\n", banda->crt->val);
        } else if (!strcmp(instruction, "SHOW")) {
            printBanda(banda, out);
        } else if (!strcmp(instruction, "UNDO")) {
            /* Add curent position in redo list and then set 
            curent position with extracted from undo stiva */
            Lista list = extractFromStiva(&undo);
            if (list) {
                int res = addListInStiva(banda->crt, &redo);
                // if (!res) {
                //     fprintf(out, "ERROR\n");
                // }
                banda->crt = list;
            }
        } else if (!strcmp(instruction, "REDO")) {
            /* Add curent position in undo list and then 
            set curent position with extracted from redo stiva */
            Lista list = extractFromStiva(&redo);
            if (list) {
                int res = addListInStiva(banda->crt, &undo);
                // if (!res) {
                //     fprintf(out, "ERROR\n");
                // }
                banda->crt = list;
            }
        }
    }
    /* free memory that is nedeed to free at this moment */
    fclose(in);
    fclose(out);
    free(instruction);
    distrugeBanda(&banda);
    distrugeStiva(&undo);
    distrugeStiva(&redo);
    return 0;
}
