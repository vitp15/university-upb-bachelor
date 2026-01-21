#pragma once

#include <bits/stdc++.h>

#include <mpi.h>
#include <pthread.h>
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#define TRACKER_RANK 0
#define MAX_FILES 10
#define MAX_FILENAME 15
#define HASH_SIZE 32
#define MAX_CHUNKS 100

#define SEED 0
#define PEER 1
#define FORCE_GET 1

#define NR_FILES 0
#define NAME 1
#define NR_SEGMENTS 2
#define HASH 3
#define START 4
#define GET_SWARM 5
#define FILE_FINISH 6
#define CLIENT_FINISH 7
#define NR_SEEDS 8
#define NR_PEERS 9
#define GET_SEED 10
#define GET_PEER 11
#define TRY_FILE 12
#define TRY_SEGMENT 13
#define GET_AGGLOMERATION 14
#define TRY_FROM_FILE 15
#define TRY_SEGMENT_HASH 16
#define GET_SEGMENT 17

using namespace std;

struct Swarm {
	vector<string> hashes;
	unordered_set<int> seeds;
	unordered_set<int> peers;
};

struct DownloadDetails {
	int rank, numtasks;
	vector<string> wanted_files;
	unordered_map<string, unordered_map<int, string>> files;
	pthread_mutex_t *lock;
};

struct UploadDetails {
	int rank, numtasks;
	unordered_set<int> waiting_clients;
	unordered_map<string, unordered_map<int, string>> files;
	pthread_mutex_t *lock;
};

void tracker(int numtasks, int rank);
void peer(int numtasks, int rank);
pair<unordered_map<string, unordered_map<int, string>>, vector<string>> read_data(int rank);
void send_swarm(Swarm &swarm, int to);
Swarm get_swarm(string filename);
string recive_segment(string wanted_file, int source, Swarm &swarm, int segment_idx);
void get_segment(DownloadDetails *download_details, unordered_set<int> &has_file,
								Swarm &swarm, string wanted_file, int segment_idx);
void update_swarm(Swarm &swarm, unordered_set<int> &has_file, string wanted_file, int rank);
