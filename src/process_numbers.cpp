#include "process_numbers.hpp"

#include <algorithm>
#include <iterator>
#include <ostream>
#include <vector>
#include <istream>

void split_odd_even(std::istream& numbers, std::ostream& odds, std::ostream& evens) {
	std::vector<int> values {std::istream_iterator<int>(numbers), std::istream_iterator<int>()};

	std::sort(values.begin(), values.end());

	std::copy_if(values.begin(), values.end(), std::ostream_iterator<int>(odds, " "),
				 [](int n) { return n % 2 != 0; });
	
	odds << '\n';

	bool first_even = true;
	std::copy_if(values.begin(), values.end(), std::ostream_iterator<int>(evens, "\n"),
				 [](int n) { return n % 2 == 0; });
}
