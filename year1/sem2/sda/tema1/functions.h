/* Plămădeală Vadim - 314CBa */
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#pragma once

typedef struct celula {
    char val;
    struct celula *urm, *pre;
} *Lista;

typedef struct {
    Lista crt;
    Lista lista;
} *Banda;

typedef struct stiva {
    Lista varf;
    struct stiva *urm;
} *Stiva;

typedef struct instructions {
    struct instructions *urm, *pre;
    int id;
    char chr;
} *CoadaInstructions;

Banda createBanda();
void distrugeBanda(Banda *banda);
Lista createCelula(char val);
Stiva createStiva();
void distrugeStiva(Stiva *stiva);
CoadaInstructions createInstruction(int id, char chr);
void distrugeCoada(CoadaInstructions *coada);
int addInstruction(CoadaInstructions *instructions, int id, char chr);
void printBanda(Banda banda, FILE *out);
int execute(Banda banda, CoadaInstructions *instructions,
                            Stiva *undo, Stiva *redo, FILE *out);
void extractInstruction(CoadaInstructions *instructions, int *id, char *chr);
int addListInStiva(Lista curent, Stiva *undo);
int move_left_at_chr(Banda banda, char chr);
int move_right_at_chr(Banda banda, char chr);
Lista extractFromStiva(Stiva *stiva);
void removeWhiteSpace(char *str);
