#include <cstddef>
#include <fstream>
#include <iostream>
#include <map>
#include <sstream>
#include <string>
#include <vector>
#include <algorithm>

using namespace std;


int distance_rec(int current_position, int number, int previous, map<int, vector<int>> &edges) {
	for (int ed: edges[current_position]) {
		if (ed == number) {
			return 1;
		}
		return 1 + distance_rec(ed, number, current_position, edges);
	}
	return 0;
}

int main (int argc, char** argv) {
	ifstream inputFile;
	inputFile.open("input.txt");

	map<int, vector<int>> net;
	if (inputFile.is_open()) {
		string line;
		while (getline(inputFile, line)) {
			size_t pos = line.find("-");
			int first_number = std::stoi(line.substr(0, pos));

			const auto substr = line.substr(pos + 1);
			std::stringstream stream(substr);

			string part;
			while (getline(stream, part, ',')) {
				const auto number = std::stoi(part);
				net[first_number].push_back(number);
				net[number].push_back(first_number);
			}
		}

		while (net.size() > 1) {
			vector<int> border;
			for (const auto& [id, neighbours] : net) {
				if (neighbours.size() < 4) {
					border.push_back(id);
				}
			}
			if (border.empty()) {
				cout << "Something went wrong! \n";
			}

			for (int id: border) {
				net.erase(id);
			}

			for (auto& [id, neighbors] : net) {
				neighbors.erase(remove_if(neighbors.begin(), neighbors.end(), [&](int neighbor) {
								return find(border.begin(), border.end(), neighbor) != border.end();
							}), neighbors.end());
			}
		}

		cout << "Result: " << net.begin()->first << "\n";

		if (inputFile.eof()) {
			cout << "Read until the end!\n";
		}

	}
	return 0;
}
