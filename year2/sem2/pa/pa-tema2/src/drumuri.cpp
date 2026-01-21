#include <bits/stdc++.h>

using namespace std;

struct Graph {
	int n, m;
	vector<unordered_map<int, int>> adj;
};

void readData(ifstream &fin, Graph &graph, Graph &reversed_graph,
											int &x, int &y, int &z);
long long minCost(Graph &graph, Graph &reversed_graph, int x, int y, int z);
void dijkstra(Graph &graph, vector<long long> &distances, int source);

int main() {
	ios::sync_with_stdio(false);
	ifstream fin("drumuri.in");
	ofstream fout("drumuri.out");
	Graph graph, reversed_graph;
	int x, y, z;
	readData(fin, graph, reversed_graph, x, y, z);
	fout << minCost(graph, reversed_graph, x, y, z) << "\n";
	fin.close();
	fout.close();
	return 0;
}

// Return min cost from x and y to z
long long minCost(Graph &graph, Graph &revrsed_graph, int x, int y, int z) {
	vector<vector<long long>> distances(3,
		vector<long long>(graph.n + 1, LONG_LONG_MAX));
	dijkstra(graph, distances[0], x);
	dijkstra(graph, distances[1], y);
	dijkstra(revrsed_graph, distances[2], z);
	long long min_dist = LONG_LONG_MAX;
	for (int i = 1; i <= graph.n; i++) {
		if (distances[0][i] != LONG_LONG_MAX &&
			distances[1][i] != LONG_LONG_MAX &&
			distances[2][i] != LONG_LONG_MAX) {
			long long curr_dist = distances[0][i] + distances[1][i] + distances[2][i];
			if (curr_dist < min_dist) {
				min_dist = curr_dist;
			}
		}
	}
	return min_dist != LONG_LONG_MAX ? min_dist : 0;
}

// Dijkstra alghoritm to get min distances in vec distances
// (exporing graph from source)
void dijkstra(Graph &graph, vector<long long> &distances, int source) {
	vector<bool> visited(distances.size());
	auto comp = [](const pair<int, long long>& a, const pair<int, long long>& b) {
		return a.second > b.second;
	};
	priority_queue<pair<int, long long>, vector<pair<int, long long>>,
						decltype(comp)> neighbours(comp);
	distances[source] = 0;
	neighbours.push({source, 0});
	while(!neighbours.empty()) {
		pair<int, long long> node = neighbours.top();
		neighbours.pop();
		visited[node.first] = true;
		for (pair<int, int> neigh : graph.adj[node.first]) {
			if (!visited[neigh.first]) {
				if (distances[node.first] + neigh.second < distances[neigh.first]) {
					distances[neigh.first] = distances[node.first] + neigh.second;
				}
				neighbours.push({neigh.first, neigh.second + distances[node.first]});
			}
		}
	}
}

// Read data from fin
void readData(ifstream &fin, Graph &graph, Graph &reversed_graph,
											int &x, int &y, int &z) {
	fin >> graph.n >> graph.m;
	reversed_graph.n = graph.n;
	reversed_graph.m = graph.m;
	graph.adj.resize(graph.n + 1);
	reversed_graph.adj.resize(reversed_graph.n + 1);
	int from = 0, to = 0, cost = 0;
	for (int i = 0; i < graph.m; i++) {
		fin >> from >> to >> cost;
		graph.adj[from][to] = cost;
		reversed_graph.adj[to][from] = cost;
	}
	fin >> x >> y >> z;
}
