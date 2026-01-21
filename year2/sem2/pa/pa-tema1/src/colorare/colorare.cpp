#include <bits/stdc++.h>

using namespace std;

const int MOD = 1'000'000'007;

int powMod(int base, long exp, int mod);
int multiplyMod(int a, int b, int mod);
void readData(ifstream &fin, long &k, long &exp_two, long &exp_three);

int main() {
	long k, exp_two, exp_three;
	ifstream fin("colorare.in");
	ofstream fout("colorare.out");
	readData(fin, k, exp_two, exp_three);
	fout << multiplyMod(powMod(2, exp_two, MOD),
						powMod(3, exp_three, MOD), MOD) << "\n";
	fout.close();
	return 0;
}

void readData(ifstream &fin, long &k, long &exp_two, long &exp_three) {
	char t = 'F', new_t;
	exp_two = exp_three = 0;
	int x;
	fin >> k;
	for (int i = 0; i < k; i++) {
		fin >> x >> new_t;
		if (t == 'F') {
			// First time
			if (new_t == 'H') {
				exp_two++;
				exp_three += x;
			} else if (new_t == 'V') {
				exp_three++;
				exp_two += (x - 1);
			}
		} else if (t == 'H') {
			if (new_t == 'H') {
				exp_three += x;
			} else if (new_t == 'V') {
				exp_two += (x - 1);
			}
		} else if (t == 'V') {
			if (new_t == 'H') {
				exp_two++;
				exp_three += (x - 1);
			} else if (new_t == 'V') {
				exp_two += x;
			}
		}
		t = new_t;
	}
}

int powMod(int base, long exp, int mod) {
	if (exp == 0) {
		return 1 % mod;
	}
	int p = 1;
	while (exp != 1) {
		if (exp & 1) {
			p = multiplyMod(p, base, mod);
			// we dont make exp--, because exp /= 2 will be without 1 for odd
		}
		base = multiplyMod(base, base, mod);
		exp /= 2;
	}
	return multiplyMod(p, base, mod);
}

int multiplyMod(int a, int b, int mod) {
	// cast to long long only for temporar multiplication result will be in int
	return ((long long) (a % mod) * (b % mod)) % mod;
}
