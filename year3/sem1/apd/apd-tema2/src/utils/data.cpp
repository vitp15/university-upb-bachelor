#include "utils.h"

unordered_map<string, unordered_map<int, string>> get_files(ifstream &fin);
vector<string> get_wanted_files(ifstream &fin);

pair<unordered_map<string, unordered_map<int, string>>, vector<string>> read_data(int rank) {
	ifstream fin("in" + to_string(rank) + ".txt");
	unordered_map<string, unordered_map<int, string>> files = get_files(fin);
	vector<string> wanted_files = get_wanted_files(fin);
	fin.close();
	pair<unordered_map<string, unordered_map<int, string>>, vector<string>> result(files, wanted_files);
	return result;
}

unordered_map<string, unordered_map<int, string>> get_files(ifstream &fin) {
	unordered_map<string, unordered_map<int, string>> files;
	int file_nrs;
	fin >> file_nrs;
	for (int i = 0; i < file_nrs; i++) {
		int file_segments;
		string file_name;
		fin >> file_name >> file_segments;
		for (int j = 0; j < file_segments; j++) {
			string segment;
			fin >> segment;
			files[file_name][j] = segment;
		}
	}
	return files;
}

vector<string> get_wanted_files(ifstream &fin) {
	vector<string> wanted_files;
	int wanted_files_nrs;
	fin >> wanted_files_nrs;
	for (int i = 0; i < wanted_files_nrs; i++) {
		string file_name;
		fin >> file_name;
		wanted_files.push_back(file_name);
	}
	return wanted_files;
}
