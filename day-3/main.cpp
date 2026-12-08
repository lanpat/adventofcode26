#include <fstream>
#include <iostream>
#include <string>
#include <vector>

using namespace std;

int main (int argc, char** argv) {
	std::ifstream inputFile;
	inputFile.open("input.txt");

	if (inputFile.is_open()) {
		string line;
		vector<string> lines;
		while (getline(inputFile, line)) {
			lines.push_back(line);
		}


		int count = 0;
		for (int l = 0; l < lines.size(); l++) {
			for (int i = 0; i < lines[l].size(); i++) {
				if (lines[l][i] == '#') {
					for (int j = i + 1; j < lines[l].size(); j++) {
						if (lines[l][j] == '#') {
							auto distance = j - i;
							if (l + distance < lines.size() && lines[l + distance][i] == '#' && lines[l + distance][j] == '#') {
								count++;
							}
						}
					}
				}
			}
		}

		cout << "Number of squares: " << count << "\n";
	} else {
		std::cout << "Could not open file!\n";
	}
	return 0;
}
