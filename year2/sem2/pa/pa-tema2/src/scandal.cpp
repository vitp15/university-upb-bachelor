#include <bits/stdc++.h>

using namespace std;

typedef vector<vector<int>> adj_list;

struct Graph {
	int n, m;
	adj_list adj;
	adj_list reversed_adj;
};

void readData(ifstream &fin, Graph &graph);
vector<int> solve(Graph &graph);
void dfs(adj_list &adj, vector<int> &order, vector<bool> &visited, int node);

int main() {
	ios::sync_with_stdio(false);
	ifstream fin("scandal.in");
	ofstream fout("scandal.out");
	Graph graph;
	readData(fin, graph);
	vector<int> invites = solve(graph);
	fout << invites.size() << "\n";
	for (int inv : invites) {
		fout << inv << "\n";
	}
	fin.close();
	fout.close();
	return 0;
}

// Solve with kosajaru alghoritm for finding SSC
// We dont need SSC but we need order of elements in this
// components
vector<int> solve(Graph &graph) {
	vector<int> invites;
	vector<int> order, ssc_order;
	vector<bool> visited1(graph.n * 2 + 1, false),
				visited2(graph.n * 2 + 1, false), visited3(graph.n * 2 + 1, false);
	// Get stack with dfs throw graph
	for (int i = 1; i <= graph.n; i++) {
		for (int node = i + graph.n; node > 0; node -= graph.n) {
			if (!visited1[node]) {
				dfs(graph.adj, order, visited1, node);
			}
		}
	}

	// Get ssc order with dfs throw reversed graph,
	// using stack from first step
	while (!order.empty()) {
		int node = order[order.size() - 1];
		order.pop_back();
		if (!visited2[node]) {
			dfs(graph.reversed_adj, ssc_order, visited2, node);
		}
	}

	// Go throw components in order,
	// and add friends that will be invited to invites
	for (int node : ssc_order) {
		if (!visited3[node]) {
			visited3[node <= graph.n ? node : node - graph.n] = true;
			visited3[node <= graph.n ? node + graph.n : node] = true;
			if (node > graph.n) {
				// I try to set conditions to false,
				// if -node is false result node is true
				invites.push_back(node - graph.n);
			}
		}
	}
	return invites;
}

// Explore graph from node using dfs (push checked nodes to order)
void dfs(adj_list &adj, vector<int> &order, vector<bool> &visited, int node) {
	order.push_back(node);
	visited[node] = true;
	for (int neigh : adj[node]) {
		if (!visited[neigh]) {
			dfs(adj, order, visited, neigh);
		}
	}
}

// Read data from fin (graph)
void readData(ifstream &fin, Graph &graph) {
	fin >> graph.n >> graph.m;
	graph.adj.resize(graph.n * 2 + 1);
	graph.reversed_adj.resize(graph.n * 2 + 1);
	int from, to, type;
	for (int i = 0; i < graph.m; i++) {
		fin >> from >> to >> type;
		// for -val i will be store graph.n + val (for posible indexing)
		if (type == 0) {
			graph.adj[graph.n + to].push_back(from);
			graph.adj[graph.n + from].push_back(to);
			graph.reversed_adj[from].push_back(graph.n + to);
			graph.reversed_adj[to].push_back(graph.n + from);
		} else if (type == 1) {
			graph.adj[graph.n + from].push_back(graph.n + to);
			graph.adj[to].push_back(from);
			graph.reversed_adj[graph.n + to].push_back(graph.n + from);
			graph.reversed_adj[from].push_back(to);
		} else if (type == 2) {
			graph.adj[graph.n + to].push_back(graph.n + from);
			graph.adj[from].push_back(to);
			graph.reversed_adj[graph.n + from].push_back(graph.n + to);
			graph.reversed_adj[to].push_back(from);
		} else if (type == 3) {
			graph.adj[to].push_back(graph.n + from);
			graph.adj[from].push_back(graph.n + to);
			graph.reversed_adj[graph.n + from].push_back(to);
			graph.reversed_adj[graph.n + to].push_back(from);
		}
	}
}
