#include <algorithm>
#include <string>
#include <iostream>

using namespace std;

int main(int argc, char** argv) {
	string seed = "snfmqphd";
	int password_start = 1679;
	int password_length = 16;

	string password = seed;

	int step = 0;
	while (password.length() < password_start + password_length) {
		auto sub_string = password.substr(step, step + 1);

		reverse(sub_string.begin(), sub_string.end());

		password += sub_string;

		step++;
	}

	std::cout << password.substr(password_start - 1, password_length) << "\n";
	return 0;
}
