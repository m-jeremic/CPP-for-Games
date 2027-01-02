#include <iostream>
#include <charconv>
#include <string>

uint64_t factorial(uint32_t x) {

	if (x == 0 || x == 1) {
		return 1;
	}

	return factorial(x - 1) * x;
}

int main() {
	std::string userInput;
	std::cout << "Enter a natural number: " << std::endl;
	std::cin >> userInput;

	bool correctInput = false;
	int number;

	while (!correctInput) {

		auto [ptr, ec] = std::from_chars(userInput.data(), userInput.data() + userInput.size(), number);

		// check if entire string is parsed, so that decimal numbers are not truncated and accepted as integrals; repeat input
		if (ptr != userInput.data() + userInput.size()) {
			std::cout << "ERROR: I expected a positive number." << std::endl;
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cin >> userInput;
		}
		// check if complete parsed number is integral greater than or equal to zero
		else if (ec == std::errc{} && number >= 0) {
			correctInput = true;
		}
		// in all other cases, repeat input
		else {
			std::cout << "ERROR: I expected a positive number." << std::endl;
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cin >> userInput;
		}
	}

	uint32_t testNumber = static_cast<uint32_t>(number);
	uint64_t result = factorial(testNumber);

	std::cout << "Factorial of number " << testNumber << " is: " << result << std::endl;

	return 0;
}
