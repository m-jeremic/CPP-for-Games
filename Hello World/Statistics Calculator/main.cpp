#include <iostream>
#include <array>
#include <cmath>
#include <string>

float max(const float* arr, int n) {
	float max = arr[0];
	for (int i = 1; i < n; i++ ) {
		if (arr[i] > max) {
			max = arr[i];
		}
	}

	return max;
}

float min(const float* arr, int n) {
	float min = arr[0];
	for (int i = 1; i < n; i++) {
		if (arr[i] < min) {
			min = arr[i];
		}
	}

	return min;
}

float sum(const float* arr, int n) {
	float sum = 0;
	for (int i = 0; i < n; i++) {
		sum += arr[i];
	}

	return sum;
}

float mean(const float* arr, int n) {
	float sumValue = sum(arr, n);
	return sumValue / n;
}

float var(const float* arr, int n) {
	float meanValue = mean(arr, n);

	float sqDiffSum = 0.0;
	for (int i = 0; i < n; ++i) {
		float diff = arr[i] - meanValue;
		sqDiffSum += diff * diff;
	}

	return sqDiffSum / n;
}

float stdDev(const float* arr, int n) {
	float variance = var(arr, n);

	return std::sqrt(variance);
}

void bubbleSort(float* arr, int n) {;

	for (int i = 0; i < n - 1; ++i) {
		for (int j = 0; j < n - i - 1; ++j) {
			if (arr[j] > arr[j + 1]) {
				std::swap(arr[j], arr[j + 1]);
			}
		}
	}

}

int main() {
	std::string userInput;
	std::cout << "Enter a number of elements of an array: " << std::endl;
	std::cin >> userInput;

	bool correctInput = false;
	int number;

	while (!correctInput) {

		auto [ptr, ec] = std::from_chars(userInput.data(), userInput.data() + userInput.size(), number);

		// check if entire string is parsed, so that decimal numbers are not truncated and accepted as integrals; repeat input
		if (ptr != userInput.data() + userInput.size()) {
			std::cout << "ERROR: I expected a positive integer." << std::endl;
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
			std::cout << "ERROR: I expected a positive integer." << std::endl;
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cin >> userInput;
		}
	}

	float* arr = new float[number] {};

	for (int j = 0; j < number; j++) {
		std::cout << "Enter element of array: " << std::endl;
		std::cin >> arr[j];

		while (std::cin.fail()) {
			std::cout << "ERROR: I expected a float." << std::endl;
			std::cin.clear();
			std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
			std::cin >> arr[j];
		}
	}

	float arrayMin = min(arr, number);
	float arrayMax = max(arr, number);
	float arraySum = sum(arr, number);
	float arrayAvg = mean(arr, number);
	float arrayVar = var(arr, number);
	float arrayStdDev = stdDev(arr, number);

	std::cout << "Minimum of array is: " << arrayMin << std::endl;
	std::cout << "Maximum of array is: " << arrayMax << std::endl;
	std::cout << "Sum of array elements is: " << arraySum << std::endl;
	std::cout << "Average of array elements is: " << arrayAvg << std::endl;
	std::cout << "Variance of array is: " << arrayVar << std::endl;
	std::cout << "Standard deviation of array is: " << arrayStdDev << std::endl;

	return 0;
}
