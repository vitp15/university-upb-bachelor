#include <bits/stdc++.h>

using namespace std;

const int UNIQUE_CHS = 8;

struct Word {
	int len;
	vector<int> ap = vector<int>(UNIQUE_CHS);
};

void getWords(ifstream &fin, vector<Word> &words,
				unordered_map<char, int> &characters, int &chs, int n);
int getMaxLen(vector<Word> &words, int n, int chs);

int main() {
	ifstream fin("criptat.in");
	ofstream fout("criptat.out");
	int n, chs = 0;
	fin >> n;
	vector<Word> words(n + 1);
	unordered_map<char, int> characters;
	getWords(fin, words, characters, chs, n);
	fin.close();
	fout << getMaxLen(words, n, chs) << "\n";
	fout.close();
	return 0;
}

void getWords(ifstream &fin, vector<Word> &words,
				unordered_map<char, int> &characters, int &chs, int n) {
	string word;
	for (int i = 0; i < n; i++) {
		fin >> word;
		words[i].len = word.length();
		for (int j = 0; j < UNIQUE_CHS; j++) {
			words[i].ap.push_back(0);
		}
		for (char ch : word) {
			if (characters.find(ch) == characters.end()) {
				characters[ch] = chs;
				chs++;
			}
			words[i].ap[characters[ch]]++;
		}
	}
}

int getMaxLen(vector<Word> &words, int n, int chs) {
	int max_len = INT_MIN, curr_len, curr_repeated;
	for (int i = 0; i < chs; i++) {
		sort(words.begin(), words.end(), [i](Word w1, Word w2) {
			if ((float) w1.ap[i] / w1.len > (float) w2.ap[i] / w2.len) {
				return true;
			} else if ((float) w1.ap[i] / w1.len < (float) w2.ap[i] / w2.len) {
				return false;
			} else {
				return w1.len > w2.len;
			}
		});
		vector<int> max_lens(n + 1);
		vector<int> appears(n + 1);
		for (int j = 0; j < n; j++) {
			curr_len = words[j].len;
			curr_repeated = words[j].ap[i];
			for (int k = 0; k < j; k++) {
				if ((max_lens[k] + words[j].len) / 2 < appears[k] + words[j].ap[i] &&
					(max_lens[k] + words[j].len > curr_len ||
					(max_lens[k] + words[j].len == curr_len &&
					appears[k] + words[j].ap[i] > curr_repeated))) {
						curr_len = words[j].len + max_lens[k];
						curr_repeated = words[j].ap[i] + appears[k];
				}
			}
			if (curr_len / 2 < curr_repeated) {
				max_lens[j] = curr_len;
				appears[j] = curr_repeated;
				if (curr_len > max_len) {
					max_len = curr_len;
				}
			} else {
				max_lens[j] = 0;
				appears[j] = 0;
			}
		}
	}
	return max_len;
}
