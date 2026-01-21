#include <bits/stdc++.h>

using namespace std;

struct Graph {
	int m;
	unordered_map<string, vector<string>> adj;
};

void readData(ifstream &fin, Graph &graph, string &start, string &dest);
int dfs(Graph &graph, string &start, string &dest);
void explore(Graph &graph, string &node,
			unordered_map<string, int> &max_paths);

int main() {
	ios::sync_with_stdio(false);
	ifstream fin("trenuri.in");
	ofstream fout("trenuri.out");
	Graph graph;
	string start, dest;
	readData(fin, graph, start, dest);
	fout << dfs(graph, start, dest) << "\n";
	fin.close();
	fout.close();
	return 0;
}

// DFS to solve task
int dfs(Graph &graph, string &start, string &dest) {
	unordered_map<string, int> max_paths;
	max_paths[dest] = 1;
	explore(graph, start, max_paths);
	return max_paths[start] != 1 || dest == start ? max_paths[start] : 0;
}

// Explore graph recursivly from node
void explore(Graph &graph, string &node,
			unordered_map<string, int> &max_paths) {
	int max_path = 0;
	max_paths[node] = max_path;
	if (graph.adj.find(node) != graph.adj.end()) {
		for (string to : graph.adj[node]) {
			if (max_paths.find(to) == max_paths.end()) {
				explore(graph, to, max_paths);
			}
			if (max_paths[to] + 1 > max_path && max_paths[to] != 0) {
				max_path = max_paths[to] + 1;
			}
		}
	}
	max_paths[node] = max_path;
}

// Read data from fin (graph)
void readData(ifstream &fin, Graph &graph, string &start, string &dest) {
	fin >> start >> dest;
	fin >> graph.m;
	string from, to;
	for (int i = 0; i < graph.m; i++) {
		fin >> from >> to;
		graph.adj[from].push_back(to);
	}
}
