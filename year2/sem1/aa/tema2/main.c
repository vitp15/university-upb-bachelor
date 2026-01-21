#include "utils.h"

int main(int argc, char* argv[]) {
	if (argc != 3) {
		printf("Valid run is:\n./main input_file output_file\n");
		return -1;
	}
	FILE *in = fopen(argv[1], "r");
	FILE *out = fopen(argv[2], "w");
	int inputs = 0;
	Node sat = toSat(in, out, &inputs);
	// printTree(sat, 0);
	// printf("\n\n");
	writeCnfSat(sat, inputs, out);
	freeAll(&sat, 1);
	fclose(in);
	fclose(out);
	return 0;
}
