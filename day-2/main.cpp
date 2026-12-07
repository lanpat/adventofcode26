#include <fstream>
#include <iostream>
#include <string>

using namespace std;

int map_to_number(char character) {
	if (character == 'r') {
		return 0;
	}
	if (character == 'o') {
		return 1;
	}
	if (character == 'y') {
		return 2;
	}
	if (character == 'g') {
		return 3;
	}
	if (character == 'b') {
		return 4;
	}
	if (character == 'v') {
		return 5;
	}
	return -1;
}

int main(int argc, char** argv) {
	// roygbvroygbvroygbvroygbvroygbvroygbvroygbvroygbv

	ifstream inputFile;
	inputFile.open("input.txt");

	string line;
	if (inputFile.is_open()) {
		while (getline(inputFile, line)){
			int current_character = 0;
			int distance_traveled = 0;
			for (std::size_t i = 0; i < line.size();i++) {
				int next_character = map_to_number(line[i]);

				if (next_character > current_character) {
					distance_traveled += next_character - current_character;
				} else {
					distance_traveled += (next_character - current_character) + 6;
				}
				current_character = next_character;
	}

	cout << "Distance traveled: " << distance_traveled << "\n";

		}
	} else {
		cout << "Could not open file!\n";
	}

	if (inputFile.bad()) {
		cout  << "Some error occured while reading!\n";
	} else if (inputFile.eof()) {
		cout << "Read file until the end\n";
	} else if (inputFile.fail()) {
		cout << "File readin failed\n";
	}

	return 0;
}
