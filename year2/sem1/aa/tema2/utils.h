#pragma once

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "list.h"

Node toSat(FILE *in, FILE *out, int *inputs);
Node treeFromOutput(Node nod, Node *all, char *used, int inputs_nr);
void writeCnfSat(Node nod, int inputs, FILE *out);
void writeAsCnfSat(Node nod, FILE *out);
Node negate(Node nod);
Node negateNod(Node nod);
Node subExpressOrrs(Node nod);
Node divideOrr(Node nod);
Node satToCnfSat(Node nod, int *nextIdx, int *clauses);
Node reduceOrCnfSat(Node nod, int nextIdx);
Node addOr(Node nod, int val, char negate);
