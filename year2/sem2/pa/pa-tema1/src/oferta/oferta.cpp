#include <bits/stdc++.h>
#include <iomanip>

using namespace std;

void readVector(ifstream &fin, int n, vector<int> &v);
double getKMinPrice(vector<int> &v, int n, int k);
double getDiscountTwo(double a, double b);
double getDiscountThree(double a, double b, double c);
void addKMinElements(vector<vector<vector<double>>> &dp,
								double val, int i, int k);
void printDP(vector<vector<vector<double>>> &dp, int n);

int main() {
	ifstream fin("oferta.in");
	ofstream fout("oferta.out");
	short n, k;
	fin >> n >> k;
	vector<int> values;
	readVector(fin, n, values);
	fin.close();
	fout << fixed << setprecision(1) << getKMinPrice(values, n, k) << "\n";
	fout.close();
	return 0;
}

void readVector(ifstream &fin, int n, vector<int> &v) {
	// to start indexing from 1
	v.push_back(0);
	int temporar;
	for (int i = 0; i < n; i++) {
		fin >> temporar;
		v.push_back(temporar);
	}
}

double getKMinPrice(vector<int> &v, int n, int k) {
	vector<vector<vector<double>>>
			dp(n + 2, vector<vector<double>>(3, vector<double>(k + 2)));
	for (int i = 0; i < 3; i++) {
		dp[0][i][0] = 1;
		dp[0][i][1] = 0;
	}
	for (int i = 1; i <= n; i++) {
		if (i == 1) {
			for (int j = 0; j < 3; j++) {
				dp[i][j][0] = 1;
				dp[2][j][0] = 1;
				dp[i][j][1] = v[i];
			}
		} else if (i == 2) {
			dp[i][0][1] = v[i] + v[i - 1];
			dp[i][1][1] = v[i] - getDiscountTwo(v[i], v[i - 1]);
			dp[i][2][1] = v[i] + v[i - 1];
		} else {
			// colon 0 if we dont combine elements
			addKMinElements(dp, v[i], i, k);

			// colon 1 if current element will be second of combined elements
			dp[i][1][0] = 1;
			dp[i][1][1] = v[i] - getDiscountTwo(v[i], v[i - 1]);

			// colon 2 if current element will be third of combined elements
			dp[i][2][0] = 1;
			dp[i][2][1] = v[i] + v[i - 1] - getDiscountThree(v[i], v[i - 1], v[i - 2]);
		}
	}
	// get k best price
	if (n != 1) {
		addKMinElements(dp, 0, n + 1, k);
	} else {
		return k == 1 ? dp[1][0][1] : -1;
	}
	if (dp[n + 1][0][0] < k) {
		return -1;
	}
	return dp[n + 1][0][k];
}

double getDiscountTwo(double a, double b) {
	return min(a, b) / 2;
}

double getDiscountThree(double a, double b, double c) {
	return min(min(a, b), c);
}

/* Copy elements from nivel i - 1 (for column1 and column2 nivel -2 and 
	-3 + value from niv -1) in current nivel i in column 0 (+new value)
    (maximum k elemets), merge all three columns from previous nivel in
	new one without dublicates (they need to be already sorted) */
void addKMinElements(vector<vector<vector<double>>> &dp,
								double val, int i, int k) {
	long unsigned int n = 1, j = 1, m = 1;
	int pos = 1;
	vector<double> *curr_col0 = &dp[i][0];
	// values to add for each element of colon
	double val0 = 0;
	double val1 = dp[i - 1][1][1];
	double val2 = dp[i - 1][2][1];
	vector<double> *column0 = &dp[i - 1][0];
	vector<double> *column1 = &dp[i - 2][0];
	vector<double> *column2 = &dp[i - 3][0];
	double last = -1;
	while (n <= (*column0)[0]
		&& j <= (*column1)[0]
		&& m <= (*column2)[0]
		&& pos <= k) {
		if ((*column0)[n] + val0 <= (*column1)[j] + val1 &&
			(*column0)[n] + val0 <= (*column2)[m] + val2) {
			if ((*column0)[n] + val0 != last) {
				last = (*column0)[n] + val0;
				(*curr_col0)[pos] = (*column0)[n] + val + val0;
				pos++;
			}
			n++;
		} else if ((*column1)[j] + val1 <= (*column0)[n] + val0 &&
					(*column1)[j] + val1 <= (*column2)[m] + val2) {
			if ((*column1)[j] + val1 != last) {
				last = (*column1)[j] + val1;
				(*curr_col0)[pos] = (*column1)[j] + val + val1;
				pos++;
			}
			j++;
		} else if ((*column2)[m] + val2 <= (*column0)[n] + val0 &&
					(*column2)[m] + val2 <= (*column1)[j] + val1) {
			if ((*column2)[m] + val2 != last) {
				last = (*column2)[m] + val2;
				(*curr_col0)[pos] = (*column2)[m] + val + val2;
				pos++;
			}
			m++;
		}
	}

	if (n - 1 == (*column0)[0]) {
		n = m;
		column0 = column2;
		val0 = val2;
	} else if (j - 1 == (*column1)[0]) {
		j = m;
		column1 = column2;
		val1 = val2;
	}

	while (n <= (*column0)[0] &&
		j <= (*column1)[0] &&
		pos <= k) {
		if ((*column0)[n] + val0 <= (*column1)[j] + val1) {
			if ((*column0)[n] + val0 != last) {
				last = (*column0)[n] + val0;
				(*curr_col0)[pos] = (*column0)[n] + val + val0;
				pos++;
			}
			n++;
		} else {
			if ((*column1)[j] + val1 != last) {
				last = (*column1)[j] + val1;
				(*curr_col0)[pos] = (*column1)[j] + val + val1;
				pos++;
			}
			j++;
		}
	}

	if (n - 1 == (*column0)[0]) {
		n = j;
		column0 = column1;
		val0 = val1;
	}

	while (n <= (*column0)[0] &&
		pos <= k) {
		if ((*column0)[n] + val0 != last) {
			last = (*column0)[n] + val0;
			(*curr_col0)[pos] = (*column0)[n] + val + val0;
			pos++;
		}
		n++;
	}
	dp[i][0][0] = pos - 1;
}

void printDP(vector<vector<vector<double>>> &dp, int n) {
	for (int i = 1; i <= n; i++) {
		for (int j = 0; j < 3; j++) {
			for (int k = 1; k <= dp[i][j][0]; k++) {
				cout << dp[i][j][k] << " ";
			}
			cout << "| ";
		}
		cout << "\n";
	}
}
