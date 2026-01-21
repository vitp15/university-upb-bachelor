#include "utils/utils.h"

unordered_map<string, Swarm> recv_files_details(int numtasks);

void tracker(int numtasks, int rank) {
	unordered_map<string, Swarm> files = recv_files_details(numtasks);
	unordered_set<int> finished;
	string start = "ACK";
	MPI_Bcast((void*) start.c_str(), start.size(), MPI_CHAR, TRACKER_RANK, MPI_COMM_WORLD);

	MPI_Status status;
	while (true) {
		char filename[MAX_FILENAME + 1] = {0};
		MPI_Recv(filename, MAX_FILENAME, MPI_CHAR, MPI_ANY_SOURCE, MPI_ANY_TAG, MPI_COMM_WORLD, &status);
		if (status.MPI_TAG == GET_SWARM) {
			Swarm &swarm = files[filename];
			swarm.peers.insert(status.MPI_SOURCE);
			send_swarm(swarm, status.MPI_SOURCE);
		} else if (status.MPI_TAG == FILE_FINISH) {
			Swarm &swarm = files[filename];
			swarm.peers.erase(status.MPI_SOURCE);
			swarm.seeds.insert(status.MPI_SOURCE);
		} else if (status.MPI_TAG == CLIENT_FINISH) {
			finished.insert(status.MPI_SOURCE);
			if ((int) finished.size() == numtasks - 1) {
				for (int i = 1; i < numtasks; i++) {
					// announe all to finish
					MPI_Send(NULL, 0, MPI_CHAR, i, TRY_FILE, MPI_COMM_WORLD);
				}
				break;
			}
		}
	}
}

unordered_map<string, Swarm> recv_files_details(int numtasks) {
	unordered_map<string, Swarm> files;
	for (int from = 1; from < numtasks; from++) {
		int num_files;
		MPI_Recv(&num_files, 1, MPI_INT, from, NR_FILES, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
		for (int i = 0; i < num_files; i++) {
			int nr_segments;
			char name[MAX_FILENAME + 1] = {0};
			MPI_Recv(name, MAX_FILENAME, MPI_CHAR, from, NAME, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			files[name].seeds.insert(from);
			bool exist = files[name].hashes.size() != 0;
			MPI_Recv(&nr_segments, 1, MPI_INT, from, NR_SEGMENTS, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
			for (int j = 0; j < nr_segments; j++) {
				char segment[HASH_SIZE + 1];
				segment[HASH_SIZE] = 0;
				MPI_Recv(segment, HASH_SIZE, MPI_CHAR, from, HASH, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
				if (!exist) {
					files[name].hashes.push_back(segment);
				}
			}
		}
	}
	return files;
}
