// SPDX-License-Identifier: BSD-3-Clause

#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>
#include <sys/types.h>
#include <time.h>

#include "os_graph.h"
#include "os_threadpool.h"
#include "log/log.h"
#include "utils.h"

#define NUM_THREADS		4

static int sum;
static os_graph_t *graph;
static os_threadpool_t *tp;

// Add node sum to total sum and process their neighbours
void process_neighbours(void *args)
{
	int idx = *(int *) args;
	os_node_t *node = graph->nodes[idx];

	sum += node->info;
	graph->visited[idx] = DONE;
	for (unsigned int i = 0; i < node->num_neighbours; i++)
		if (graph->visited[node->neighbours[i]] == NOT_VISITED) {
			int *node_idx = calloc(1, sizeof(int));

			*node_idx = node->neighbours[i];
			graph->visited[node->neighbours[i]] = PROCESSING;
			os_task_t *new_task = create_task(process_neighbours, (void *) node_idx, free);

			enqueue_task(tp, new_task);
		}
}

static void process_node(unsigned int idx)
{
	int *node_idx = calloc(1, sizeof(int));
	*node_idx = idx;
	graph->visited[idx] = PROCESSING;
	os_task_t *new_task = create_task(process_neighbours, (void *) node_idx, free);

	enqueue_task(tp, new_task);
	pthread_mutex_unlock(tp->mutex);
}

int main(int argc, char *argv[])
{
	FILE *input_file;

	if (argc != 2) {
		fprintf(stderr, "Usage: %s input_file\n", argv[0]);
		exit(EXIT_FAILURE);
	}

	input_file = fopen(argv[1], "r");
	DIE(input_file == NULL, "fopen");

	graph = create_graph_from_file(input_file);

	tp = create_threadpool(NUM_THREADS);
	process_node(0);
	wait_for_completion(tp);
	destroy_threadpool(tp);

	printf("%d", sum);

	return 0;
}
