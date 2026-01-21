#include <bits/stdc++.h>

using namespace std;

void addInQueue(ifstream &fin, int n, queue<int> &v);
int maxCompresedLen(queue<int> &v, queue<int> &w);

int main() {
	ifstream fin("compresie.in");
	ofstream fout("compresie.out");
	int n, m;
	queue<int> v;
	queue<int> w;
	fin >> n;
	addInQueue(fin, n, v);
	fin >> m;
	addInQueue(fin, m, w);
	fin.close();
	fout << maxCompresedLen(v, w) << "\n";
	fout.close();
	return 0;
}

void addInQueue(ifstream &fin, int n, queue<int> &v) {
	int temporar;
	for (int i = 0; i < n; i++) {
		fin >> temporar;
		v.push(temporar);
	}
}

int maxCompresedLen(queue<int> &v, queue<int> &w) {
	int max_len = 0, from_v = 0, from_w = 0;
	while ((!v.empty() && !w.empty()) ||
			(!w.empty() && from_v > from_w) ||
			(!v.empty() && from_v < from_w)) {
		if (from_v == from_w) {
			from_v = v.front();
			from_w = w.front();
			v.pop();
			w.pop();
			// rise len from time (if we cant make equal vectors we return -1)
			max_len++;
		}
		while (from_v > from_w && !w.empty()) {
			from_w += w.front();
			w.pop();
		}
		while (from_v < from_w && !v.empty()) {
			from_v += v.front();
			v.pop();
		}
	}
	if (!v.empty() || !w.empty()) {
		return -1;
	} else {
		return max_len;
	}
}
