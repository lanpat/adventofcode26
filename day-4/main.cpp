#include <iostream>
#include <fstream>
#include <string>

using namespace std;

int main(int argc, char** argv) {
	ifstream inputFile("input.txt");

	if (!inputFile.is_open()) {
		cout << "Could not open file!\n";
		return 1;
	}

	string line;
	long long count_instructions = 0;

	while (getline(inputFile, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}
		if (line.empty()) {
			continue;
		}

		int shortest_len = line.size();
		string best_pattern = "";

		for (int len = 1; len <= line.size(); len++) {
			string pattern(len, '?');
			bool valid = true;

			for (int j = 0; j < line.size(); j++) {
				if (line[j] != '?') {
					int pos = j % len;
					if (pattern[pos] == '?') {
						pattern[pos] = line[j];
					} else if (pattern[pos] != line[j]) {
						valid = false;
						break;
					}
				}
			}

			if (valid) {
				for (char& c : pattern) {
					if (c == '?') c = 'r';
				}
				shortest_len = len;
				best_pattern = pattern;
				break;
			}
		}

		cout << "local: " << line << " - " << best_pattern << " - " << shortest_len << "\n";
		count_instructions += shortest_len;
	}

	cout << "Instructions: " << count_instructions << "\n";
	return 0;
}
