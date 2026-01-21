#include "utils.h"

void send_swarm(Swarm &swarm, int to) {
	int nr_segments = swarm.hashes.size();
	int nr_seeds = swarm.seeds.size();
	int nr_peers = swarm.peers.size();
	MPI_Send(&nr_segments, 1, MPI_INT, to, NR_SEGMENTS, MPI_COMM_WORLD);
	for (string segment : swarm.hashes) {
		MPI_Send(segment.c_str(), HASH_SIZE, MPI_CHAR, to, HASH, MPI_COMM_WORLD);
	}
	MPI_Send(&nr_seeds, 1, MPI_INT, to, NR_SEEDS, MPI_COMM_WORLD);
	for (int seed : swarm.seeds) {
		MPI_Send(&seed, 1, MPI_INT, to, GET_SEED, MPI_COMM_WORLD);
	}
	MPI_Send(&nr_peers, 1, MPI_INT, to, NR_PEERS, MPI_COMM_WORLD);
	for (int peer : swarm.peers) {
		MPI_Send(&peer, 1, MPI_INT, to, GET_PEER, MPI_COMM_WORLD);
	}
}

Swarm get_swarm(string filename) {
	Swarm swarm;
	MPI_Send(filename.c_str(), filename.size(), MPI_CHAR, TRACKER_RANK, GET_SWARM, MPI_COMM_WORLD);
	int nr_segments, nr_seeds, nr_peers;
	MPI_Recv(&nr_segments, 1, MPI_INT, TRACKER_RANK, NR_SEGMENTS, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
	for (int i = 0; i < nr_segments; i++) {
		char segment[HASH_SIZE + 1];
		segment[HASH_SIZE] = 0;
		MPI_Recv(segment, HASH_SIZE, MPI_CHAR, TRACKER_RANK, HASH, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
		swarm.hashes.push_back(segment);
	}
	MPI_Recv(&nr_seeds, 1, MPI_INT, TRACKER_RANK, NR_SEEDS, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
	for (int i = 0; i < nr_seeds; i++) {
		int seed;
		MPI_Recv(&seed, 1, MPI_INT, TRACKER_RANK, GET_SEED, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
		swarm.seeds.insert(seed);
	}
	MPI_Recv(&nr_peers, 1, MPI_INT, TRACKER_RANK, NR_PEERS, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
	for (int i = 0; i < nr_peers; i++) {
		int peer;
		MPI_Recv(&peer, 1, MPI_INT, TRACKER_RANK, GET_PEER, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
		swarm.peers.insert(peer);
	}
	return swarm;
}

string recive_segment(string wanted_file, int source, Swarm &swarm, int segment_idx) {
	char segment[5] = {0};
	MPI_Send(wanted_file.c_str(), wanted_file.size(), MPI_CHAR, source, TRY_FROM_FILE, MPI_COMM_WORLD);
	char hash_and_segment[HASH_SIZE + 1 + sizeof(int)] = {0};
	memcpy(hash_and_segment, swarm.hashes[segment_idx].c_str(), HASH_SIZE);
	int *segment_int_start = (int*) (hash_and_segment + HASH_SIZE + 1);
	*segment_int_start = segment_idx;
	MPI_Send(hash_and_segment, HASH_SIZE + 1 + sizeof(int), MPI_CHAR, source, TRY_SEGMENT_HASH, MPI_COMM_WORLD);

	MPI_Recv(segment, 5, MPI_CHAR, source, GET_SEGMENT, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
	return segment;
}

void get_segment(DownloadDetails *download_details, unordered_set<int> &has_file,
								Swarm &swarm, string wanted_file, int segment_idx) {
	string segment = "NACK";
	while (segment == "NACK") {
		int min_aglomeration = INT_MAX, min_aglomeration_source;
		for (int source : has_file) {
			int aglomeration;
			MPI_Send(wanted_file.c_str(), wanted_file.size(), MPI_CHAR, source, TRY_FILE, MPI_COMM_WORLD);
			MPI_Send(&segment_idx, 1, MPI_INT, source, TRY_SEGMENT, MPI_COMM_WORLD);
			MPI_Recv(&aglomeration, 1, MPI_INT, source, GET_AGGLOMERATION, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			if (aglomeration != -1) {
				if (aglomeration == 0) {
					segment = recive_segment(wanted_file, source, swarm, segment_idx);
					break;
				}
				if (aglomeration <= min_aglomeration) {
					min_aglomeration = aglomeration;
					min_aglomeration_source = source;
				}
			}
		}
		if (segment == "NACK" && min_aglomeration != INT_MAX) {
			char force_get = FORCE_GET;
			MPI_Send(&force_get, 1, MPI_CHAR, min_aglomeration_source, TRY_FILE, MPI_COMM_WORLD);
			
			segment = recive_segment(wanted_file, min_aglomeration_source, swarm, segment_idx);
		} else { 
			// not our case but for general if we will be in this case, try to get updated swarms
			update_swarm(swarm, has_file, wanted_file, download_details->rank);
		}
	}
	if (segment != "NACK") {
		pthread_mutex_lock(download_details->lock);
		download_details->files[wanted_file][segment_idx] = swarm.hashes[segment_idx];
		pthread_mutex_unlock(download_details->lock);
	}
}

void update_swarm(Swarm &swarm, unordered_set<int> &has_file, string wanted_file, int rank) {
	swarm = get_swarm(wanted_file);
	has_file.insert(swarm.seeds.begin(), swarm.seeds.end());
	has_file.insert(swarm.peers.begin(), swarm.peers.end());
	has_file.erase(rank);
}
