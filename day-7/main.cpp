#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <tuple>
#include <vector>

using namespace std;

void parse_x_y(string &coordinates, int &x, int &y) {
	stringstream split(coordinates);
	string part;

	string locationX;
	string locationY;
	while (getline(split, part, ',')) {
		if (locationX.empty()) {
			locationX = part;
		} else if (locationY.empty()) {
			locationY = part;
		}
	}

	x = stoi(locationX);
	y = stoi(locationY);

}

void follow_instruction(vector<tuple<string, vector<string>>> allInstructions) {
	map<string, vector<int>> allResolvedLocations;

	for (const auto &_not_used: allInstructions) {
		for (const auto &entry: allInstructions) {
			auto key = std::get<0>(entry);
			auto value = std::get<1>(entry);
			auto alreadyResolved = allResolvedLocations.find(key);
			if (alreadyResolved != allResolvedLocations.end()) {
				continue;
			}

			auto foundAt = std::find(value.begin(), value.end(), "at");
			if (foundAt != value.end()) {
				string coordinates = value[2];

				int x;
				int y;
				parse_x_y(coordinates, x, y);

				allResolvedLocations[key].push_back(x);
				allResolvedLocations[key].push_back(y);
				continue;
			}

			auto foundFrom = std::find(value.begin(), value.end(), "from");
			if (foundFrom != value.end()) {
				auto coordinates = value[1];

				auto targetResolved = allResolvedLocations.find(value[3]);
				if (targetResolved == allResolvedLocations.end()) {
					continue;
				}
				int a;
				int b;

				parse_x_y(coordinates, a, b);


				int x = targetResolved->second[0];
				int y = targetResolved->second[1];
				allResolvedLocations[key].push_back(x + a);
				allResolvedLocations[key].push_back(y + b);
				continue;
			}

			auto foundBetween = std::find(value.begin(), value.end(), "between");
			if (foundBetween != value.end()) {
				auto locationA = value[2];
				auto locationB = value[4];

				auto targetAResolved = allResolvedLocations.find(locationA);
				if (targetAResolved == allResolvedLocations.end()) {
					continue;
				}

				auto targetBResolved = allResolvedLocations.find(locationB);
				if (targetBResolved == allResolvedLocations.end()) {
					continue;
				}

				int x_a = targetAResolved->second[0];
				int y_a = targetAResolved->second[1];

				int x_b = targetBResolved->second[0];
				int y_b = targetBResolved->second[1];

				int diff_x = x_a - x_b;
				int diff_y = y_a - y_b;

				allResolvedLocations[key].push_back((x_a + x_b) / 2);
				allResolvedLocations[key].push_back((y_a + y_b) / 2);
			}
		}
	}

	for (const auto &[key, value]: allResolvedLocations) {
		if (key != "SHOVEL") continue;
		cout << "Key: " << key << " ";
		for (const auto &val: value) {
			cout << val << " ";
		}
		cout << "\n";
	}
}

int main(int argc, char** argv) {

	ifstream inputFile;
	inputFile.open("input.txt");


	vector<tuple<string, vector<string>>> instructions;
	if (inputFile.is_open()) {
		string line;
		while (getline(inputFile, line)) {
			stringstream lineStream(line);

			string firstPart = "";
			string part;

			vector<string> sinlgeLine;
			while (getline(lineStream, part, ' ')) {
				if (firstPart.empty()) {
					firstPart = part;
				} else {
					sinlgeLine.push_back(part);
				}
			}
			instructions.push_back(std::make_tuple(firstPart, sinlgeLine));

		}

		follow_instruction(instructions);

		if (inputFile.eof()) {
			cout << "File read until the end!\n";
		}
	}


	return 0;
}
