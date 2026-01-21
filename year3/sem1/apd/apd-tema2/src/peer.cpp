#include "utils/utils.h"

void send_files_details(unordered_map<string, unordered_map<int, string>> &files, int rank);
void write_out_file(string filename, vector<string> &segments);
bool downloaded_all_segments(vector<string> &correct_hashes, unordered_map<int, string> hashes);
void check_agglomeration(UploadDetails &upload_details);
void *download_thread_func(void *arg);
void *upload_thread_func(void *arg);

void peer(int numtasks, int rank) {
    pthread_t download_thread;
    pthread_t upload_thread;
    void *status;
    int r;

	pair<unordered_map<string, unordered_map<int, string>>, vector<string>> read_result =
		read_data(rank);
	unordered_map<string, unordered_map<int, string>> files = read_result.first;
	vector<string> wanted_files = read_result.second;
	send_files_details(files, rank);

	char start[4] = {0};
	MPI_Bcast(start, 3, MPI_CHAR, TRACKER_RANK, MPI_COMM_WORLD);
	if (strcmp(start, "ACK")) {
		printf("Client recive something else than ACK when wait to start");
		return;
	}

	pthread_mutex_t lock;
	unordered_set<int> waiting_clients;
	DownloadDetails download_details;
	UploadDetails upload_details;

	pthread_mutex_init(&lock, NULL);

	upload_details.numtasks = download_details.numtasks = numtasks;
	upload_details.rank = download_details.rank = rank;
	download_details.wanted_files = wanted_files;
	upload_details.files = download_details.files = files;
	upload_details.lock = download_details.lock = &lock;
	upload_details.waiting_clients = waiting_clients;

    r = pthread_create(&download_thread, NULL, download_thread_func, (void *) &download_details);
    if (r) {
        printf("Eroare la crearea thread-ului de download\n");
        exit(-1);
    }

    r = pthread_create(&upload_thread, NULL, upload_thread_func, (void *) &upload_details);
    if (r) {
        printf("Eroare la crearea thread-ului de upload\n");
        exit(-1);
    }

	check_agglomeration(upload_details);

    r = pthread_join(download_thread, &status);
    if (r) {
        printf("Eroare la asteptarea thread-ului de download\n");
        exit(-1);
    }

    r = pthread_join(upload_thread, &status);
    if (r) {
        printf("Eroare la asteptarea thread-ului de upload\n");
        exit(-1);
    }
	pthread_mutex_destroy(&lock);
}

void *download_thread_func(void *arg) {
    DownloadDetails *download_details = (DownloadDetails*) arg;
	int downloaded_segments = 0;
	for (string wanted_file : download_details->wanted_files) {
		Swarm swarm = get_swarm(wanted_file);
		unordered_set<int> has_file;
		update_swarm(swarm, has_file, wanted_file, download_details->rank);
		for (int i = 0; i < (int) swarm.hashes.size(); i++, downloaded_segments++) {
			if (downloaded_segments % 10 == 0 && i != 0) {
				update_swarm(swarm, has_file, wanted_file, download_details->rank);
			}
			get_segment(download_details, has_file, swarm, wanted_file, i);
		}

		bool downloaded_all;
		pthread_mutex_lock(download_details->lock);
		downloaded_all = downloaded_all_segments(swarm.hashes, download_details->files[wanted_file]);
		pthread_mutex_unlock(download_details->lock);

		if (downloaded_all) {
			MPI_Send(wanted_file.c_str(), wanted_file.size(), MPI_CHAR, TRACKER_RANK, FILE_FINISH, MPI_COMM_WORLD);
			write_out_file("client" + to_string(download_details->rank) + "_" + wanted_file, swarm.hashes);
		}
	}
	MPI_Send(NULL, 0, MPI_INT, TRACKER_RANK, CLIENT_FINISH, MPI_COMM_WORLD);
    return NULL;
}

void *upload_thread_func(void *arg) {
    UploadDetails *upload_details = (UploadDetails*) arg;
	while (true) {
		char filename[MAX_FILENAME + 1] = {0};
		int segment;
		char hash[HASH_SIZE + 1 + sizeof(int)] = {0};
		MPI_Status status;
		MPI_Recv(filename, MAX_FILENAME, MPI_CHAR, MPI_ANY_SOURCE, TRY_FROM_FILE, MPI_COMM_WORLD, &status);
		if (filename[0] == 0) {
			// all clients finished, end work
			break;
		}
		MPI_Recv(hash, HASH_SIZE + 1 + sizeof(int), MPI_CHAR, status.MPI_SOURCE, TRY_SEGMENT_HASH, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
		segment = *((int*) (hash + HASH_SIZE + 1));
		string segment_str;

		pthread_mutex_lock(upload_details->lock);
		if (upload_details->files[filename][segment] == hash) {
			segment_str = "ACK";
		} else {
			segment_str = "NACK";
		}
		upload_details->waiting_clients.erase(status.MPI_SOURCE);
		pthread_mutex_unlock(upload_details->lock);
		
		MPI_Send(segment_str.c_str(), segment_str.size(), MPI_CHAR, status.MPI_SOURCE, GET_SEGMENT, MPI_COMM_WORLD);
	}
    return NULL;
}

void check_agglomeration(UploadDetails &upload_details) {
	while (true) {
		char filename[MAX_FILENAME + 1] = {0};
		int segment;
		MPI_Status status;
		MPI_Recv(filename, MAX_FILENAME, MPI_CHAR, MPI_ANY_SOURCE, TRY_FILE, MPI_COMM_WORLD, &status);
		if (filename[0] == FORCE_GET) {
			pthread_mutex_lock(upload_details.lock);
			upload_details.waiting_clients.insert(status.MPI_SOURCE);
			pthread_mutex_unlock(upload_details.lock);
			continue;
		} else if (filename[0] == 0) {
			// all clients ended - finish work
			MPI_Send(NULL, 0, MPI_CHAR, upload_details.rank, TRY_FROM_FILE, MPI_COMM_WORLD);
			break;
		}
		MPI_Recv(&segment, 1, MPI_INT, status.MPI_SOURCE, TRY_SEGMENT, MPI_COMM_WORLD, MPI_STATUS_IGNORE);
		int aglomeration;
		pthread_mutex_lock(upload_details.lock);
		aglomeration = upload_details.files[filename][segment] != "" ?
								upload_details.waiting_clients.size() : -1;
		if (!aglomeration) {
			// if no aglomeration add source by deffault in waiting clients
			upload_details.waiting_clients.insert(status.MPI_SOURCE);
		}
		pthread_mutex_unlock(upload_details.lock);
		MPI_Send(&aglomeration, 1, MPI_INT, status.MPI_SOURCE, GET_AGGLOMERATION, MPI_COMM_WORLD);
	}
}

void send_files_details(unordered_map<string, unordered_map<int, string>> &files, int rank) {
	int num_files = files.size();
	MPI_Send(&num_files, 1, MPI_INT, TRACKER_RANK, NR_FILES, MPI_COMM_WORLD);
	for (auto it : files) {
		int nr_segments = it.second.size();
		MPI_Send(it.first.c_str(), it.first.size(), MPI_CHAR, TRACKER_RANK, NAME, MPI_COMM_WORLD);
		MPI_Send(&nr_segments, 1, MPI_INT, TRACKER_RANK, NR_SEGMENTS, MPI_COMM_WORLD);
		for (int i = 0; i < nr_segments; i++) {
			MPI_Send(it.second[i].c_str(), HASH_SIZE, MPI_CHAR, TRACKER_RANK, HASH, MPI_COMM_WORLD);
		}
	}
}

void write_out_file(string filename, vector<string> &segments) {
	ofstream fout(filename);
	for (string segment : segments) {
		fout << segment << endl;
	}
	fout.close();
}

bool downloaded_all_segments(vector<string> &correct_hashes, unordered_map<int, string> hashes) {
	for (int i = 0; i < (int) correct_hashes.size(); i++) {
		if (correct_hashes[i] != hashes[i]) {
			return false;
		}
	}
	return true;
}
