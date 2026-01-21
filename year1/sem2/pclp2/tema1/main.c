#include "structs.h"
#include "functions.h"

#define OP_NRS 8
#define MAX 8

int main(int argc, char const *argv[]) {
	/* If we dosent get arguments return -1 */
	if (argc < 2) {
		// printf("Give a binary file as argument");
		return -1;
	}
	/* Open file that we get as argument if open fails return -1 */
	FILE *in = fopen((char*) argv[1], "rb");
	if (!in) {
		// printf("Opening file %s : Failed\n", argv[1]);
		return -1;
	}
	int nr = 0, index = 0;
	/* Alloc memory for char* in that we will scan instructions,
	and also alloc memory for operations vector */
	char *operation = calloc(MAX, sizeof(*operation));
	void **operations = calloc(OP_NRS, sizeof(*(void (**)(void*)) operations));
	if (!operations || !operation) {
		// printf("Error wich memory alloc\n");
		return -1;
	}
	/* Read number of sensors */
	fread(&nr, sizeof(nr), 1, in);
	/* Read sensors data from binary file */
	sensor *sensors = readVector(nr, in);
	if (!sensors) {
		// printf("Error on reading from binary file\n");
		return -1;
	}
	/* Sort our vector of sensors */
	qsort(sensors, nr, sizeof(*sensors), cmpfunc);
	/* Get operations */
	get_operations(operations);
	/* Scan and execute each instruction */
	do {
		scanf("%s", operation);
		if (!strcmp(operation, "print")) {
			scanf("%d", &index);
			print(sensors, nr, index);
		} else if (!strcmp(operation, "analyze")) {
			scanf("%d", &index);
			analyze(sensors, nr, index, operations);
		} else if (!strcmp(operation, "clear")) {
			clean(&sensors, &nr);
		}
	} while (strcmp(operation, "exit"));
	/* Free all memory */
	freeVector(sensors, nr);
	free(operations);
	free(operation);
	fclose(in);
	return 0;
}
