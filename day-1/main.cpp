#include <iostream>
#include <fstream>
#include <string>
#include <map>

using namespace std;

int main(int argc, char** argv) {
	std::ifstream inputFile;
	inputFile.open("input.txt");

	map<string, int> count;

	std::string line;
	if (inputFile.is_open()) {
		while (getline(inputFile, line)) {
			auto elem = count.find(line);
			if (elem != count.end()) {
				elem->second++;
			} else {
				count[line] = 1;
			}
		}
	} else {
		std::cout << "Could not open file!\n";
	}

	int first = -1;
	string first_value = "";
	int second = -1;
	string second_value = "";
	int third = -1;
	string third_value = "";

	for (const auto& entry : count) {
		if (entry.second > first) {
			third = second;
			third_value = second_value;

			second = first;
			second_value = first_value;

			first = entry.second;
			first_value = entry.first;
		} else if (entry.second > second) {
			third = second;
			third_value = second_value;

			second = entry.second;
			second_value = entry.first;
		} else if (entry.second > third) {
			third = entry.second;
			third_value = entry.first;
		}

	}

	cout << "First: " << first_value << "\n";
	cout << "Second: " << second_value << "\n";
	cout << "Third: " << third_value << "\n";

	cout << "Result: " << std::stoi (first_value) * std::stoi(second_value) * std::stoi(third_value) << "\n";

	if (inputFile.bad()) {
		cout << "Some error occured while reading\n";
	} else if (inputFile.eof()) {
		cout << "Read file until the end\n";
	} else if (inputFile.fail()) {
		cout << "File reading failed\n";
	}

	return 0;
}
