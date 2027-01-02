#include <iostream>
#include <vector>
#include <algorithm>
#include <print>

int main() {
	
	std::vector<int> vec = { 0, 1, 2, 3, 4, 5, 6, 7, 8, 9, 10 };

	auto oddNums = std::remove_if(vec.begin(), vec.end(), [](int n) { return n % 2 != 0;});

	vec.erase(oddNums, vec.end());

	std::println("{}", vec);

	return 0;
}
