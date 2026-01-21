#include <bits/stdc++.h>
#include <iomanip>

using namespace std;

struct Solution {
	double p;
	double c;
};

void readVector(ifstream &fin, int n, vector<int> &v);
void swap(Solution &s1, Solution &s2);
Solution getOptimal(Solution s1, Solution s2);

int main() {
	ifstream fin("servere.in");
	ofstream fout("servere.out");

	// Read data
	int n;
	fin >> n;
	vector<int> p;
	vector<int> c;
	p.reserve(n + 1);
	c.reserve(n + 1);
	readVector(fin, n, p);
	readVector(fin, n, c);
	if (p.size() == 0 || c.size() == 0) {
		return 0;
	}
	fin.close();

	// get optimal solution
	Solution curr_optimal = {(double) p[0], (double) c[0]};
	for (int i = 1; i < n; i++) {
		curr_optimal = getOptimal(curr_optimal, {(double) p[i], (double) c[i]});
	}
	fout << fixed << setprecision(1) << curr_optimal.p << "\n";
	fout.close();
	return 0;
}

void readVector(ifstream &fin, int n, vector<int> &v) {
	int temporar;
	for (int i = 0; i < n; i++) {
		fin >> temporar;
		v.push_back(temporar);
	}
}

Solution getOptimal(Solution s1, Solution s2) {
	if (s2.p < s1.p || (s2.p == s1.p && s2.c < s1.c)) {
		swap(s1, s2);
	}
	double new_s2_p = s2.p - abs(s2.c - s1.c);
	if (new_s2_p < s1.p) {
		double old_s1_p = s1.p;
		s1.p = (s1.p + new_s2_p) / 2;
		// |s2.c - new_s1_c| = s2.p - s1.p
		double diff = s2.p - s1.p;
		double new_s1_c = s2.c + diff;
		if (old_s1_p - abs(s1.c - new_s1_c) == s1.p) {
			s1.c = new_s1_c;
		} else {
			s1.c = s2.c - diff;
		}
	}
	return s1;
}

void swap(Solution &s1, Solution &s2) {
	Solution temp = s1;
	s1 = s2;
	s2 = temp;
}
