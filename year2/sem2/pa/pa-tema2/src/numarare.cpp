#include <bits/stdc++.h>

#define MOD 1'000'000'007

using namespace std;

struct Graph {
	int n, m;
	vector<vector<int>> adj;
};

void readData(ifstream &fin, Graph &graph1, Graph &graph2);
void readGraph(ifstream &fin, Graph &graph);
int dfs(Graph &graph1, Graph &graph2);
void explore(Graph &graph1, Graph &graph2, int start, int dest,
					vector<char> &visited, vector<int> &ways);
bool existPath(int node, vector<int> &adj);

int main() {
	ios::sync_with_stdio(false);
	ifstream fin("numarare.in");
	ofstream fout("numarare.out");
	Graph graph1, graph2;
	readData(fin, graph1, graph2);
	fout << dfs(graph1, graph2) << "\n";
	fin.close();
	fout.close();
	return 0;
}

// DFS to solve task
int dfs(Graph &graph1, Graph &graph2) {
	vector<char> visited = vector<char>(graph1.n + 1, -1);
	vector<int> ways = vector<int>(graph1.n + 1, 0);
	int start = 1, dest = graph1.n;
	explore(graph1, graph2, start, dest, visited, ways);
	return ways[start];
}

// Explore graph from node to start
void explore(Graph &graph1, Graph &graph2, int start, int dest,
					vector<char> &visited, vector<int> &ways) {
	// to simulate stack (recursive will be stack overflow)
	vector<int> stack_nodes;
	stack_nodes.push_back(start);
	while (!stack_nodes.empty()) {
		int node = stack_nodes[stack_nodes.size() - 1];
		visited[node] = 0;
		bool added_in_stack = false;
		for (int i : graph1.adj[node]) {
			if (existPath(i, graph2.adj[node])) {
				if (i == dest) {
					ways[node] = (ways[node] + 1) % MOD;
				} else {
					if (visited[i] == -1) {
						stack_nodes.push_back(i);
						added_in_stack = true;
						break;
					}
					ways[node] = (ways[node] + ways[i]) % MOD;
				}
			}
		}
		if (added_in_stack) {
			continue;
		}
		stack_nodes.pop_back();
		visited[node] = 1;
	}
}

// check if exist node in vec adj
bool existPath(int node, vector<int> &adj) {
	for (int i : adj) {
		if (i == node) {
			return true;
		}
	}
	return false;
}

// Read data from fin (graph)
void readData(ifstream &fin, Graph &graph1, Graph &graph2) {
	fin >> graph1.n >> graph1.m;
	graph2.n = graph1.n;
	graph2.m = graph1.m;
	graph1.adj.resize(graph1.n + 1);
	graph2.adj.resize(graph2.n + 1);
	readGraph(fin, graph1);
	readGraph(fin, graph2);
}

// Read graph from fin
void readGraph(ifstream &fin, Graph &graph) {
	int from = 0, to = 0;
	for (int i = 0; i < graph.m; i++) {
		fin >> from >> to;
		graph.adj[from].push_back(to);
	}
}
