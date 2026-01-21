#pragma once
#include "structs.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

sensor* readVector(int nr, FILE *in);
void freeVector(sensor *sensors, int nr);
int cmpfunc(const void *a, const void *b);
void print(sensor *sensors, int nr, int index);
void analyze(sensor *sensors, int nr, int index, void **operations);
void get_operations(void *operations);
void removeSensor(sensor **sensors, int *nr, int index);
void clean(sensor **sensors, int *nr);
