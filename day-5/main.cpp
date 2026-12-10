#include <algorithm>
#include <iostream>
#include <fstream>
#include <map>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

int calculate(int value, string operations) {
	if (operations == "[9]" && value == 0) {
		return 9;
	} else if (operations == "[9]") {
		return std::stoi(std::to_string(value) + "9");
	} else if (operations == "[4]" && value == 0) {
		return 4;
	} else if (operations == "[4]") {
		return std::stoi(std::to_string(value) + "4");
	} else if (operations == "[0->2]") {
		string text = std::to_string(value);
		std::replace(text.begin(), text.end(),'0', '2');
		return std::stoi(text);
	} else if (operations == "[1->9]") {
		string text = std::to_string(value);
		std::replace(text.begin(), text.end(),'1', '9');
		return std::stoi(text);
	} else if (operations == "[*7]") {
		if (value == 0) return 0;
		value *= 7;
		return value;
	} else if (operations == "[*8]") {
		if (value == 0) return 0;
		value *= 8;
		return value;
	} else if (operations == "[bksp]") {
		const auto tmp_value = std::to_string(value);
		const auto bksp_value = tmp_value.substr(0, tmp_value.size() - 1);
		if (bksp_value == "") {
			return 0;
		} else {
			return std::stoi(bksp_value);
		}
	} else if (operations == "[/2]") {
		if (value == 0) {
			return 0;
		} else {
			value = value / 2;
			return value;
		}
	} else if (operations == "[oct]") {
		ostringstream out;
		out << std::oct << value;
		return std::stoi(out.str());
	}
	return 0;
}

int main (int argc, char** argv) {
	ifstream inputFile;
	inputFile.open("input.txt");


	if (inputFile.is_open()) {
		string line;

		vector<string> operations;
		while (getline(inputFile, line)) {
			stringstream stringStream(line);
			string part;
			while (getline(stringStream, part, ' ')) {
				operations.push_back(part);
			}
		}

		vector<vector<string>> permutations;
		sort(operations.begin(), operations.end());

		for (const auto i: operations) {
			for (const auto j: operations) {
				for (const auto k:operations) {
					vector<string> perm({i, j, k});

					sort(perm.begin(), perm.end());
					do {
						permutations.push_back(perm);
					} while (next_permutation(perm.begin(), perm.end()));
				}
			}
		}

		sort(permutations.begin(), permutations.end());


		map<int, vector<string>> uniqueValues;
		for (const auto el: permutations) {
			if (el.size() <= 3) {
				int value = 0;
				for (const auto e: el) {
					cout << e;
					value = calculate(value, e);
				}
				uniqueValues[value] = el;
				cout << "\n";
			}
		}

		int sum = 0;
		for (const auto val: uniqueValues) {
			cout << val.first << "\n";
			sum += val.first;
		}

		cout << "Sum: " << sum << "\n";

		if (inputFile.eof()){
			cout << "Read file until the end\n";
		}
	}

}
