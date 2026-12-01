// ------------------------- Your tests - student_gtests.cpp ----------------------------- //
// Your own GoogleTest suite for split_odd_even. It is graded: the autograder runs it against a
// correct implementation and against several with one bug each. A test is worth something only
// when it passes on the correct implementation and fails on a broken one, so a test that always
// fails (or that tests nothing) earns nothing.
//
// One example is given. Add tests of your own: the order the numbers come out in, the format of
// each file, and the edges (no numbers at all, only odds, only evens, negative numbers).
// --------------------------------------------------------------------------------------- //

#include <gtest/gtest.h>

#include <sstream>
#include <string>

#include "process_numbers.hpp"

TEST(ProcessNumbersTests, EvensAreWrittenOneToALine) {
    std::istringstream numbers{"4 2 6"};
    std::ostringstream odds;
    std::ostringstream evens;
    split_odd_even(numbers, odds, evens);
    EXPECT_EQ(evens.str(), "2\n4\n6\n");
	EXPECT_EQ(odds.str(), "\n");
}

// ADD YOUR TESTS HERE:

TEST(ProcessNumbersTest, OddsOnOneLine) {
	std::istringstream numbers{"9 1 5 3"};
	std::ostringstream odds;
	std::ostringstream evens;
	split_odd_even(numbers, odds, evens);
	EXPECT_EQ(odds.str(), "1 3 5 9 \n");
	EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, SortsMixedNumbers) {
	std::istringstream numbers{"10 3 8 1 6 7 2"};
	std::ostringstream odds;
	std::ostringstream evens;
	split_odd_even(numbers, odds, evens);
	EXPECT_EQ(odds.str(), "1 3 7 \n");
	EXPECT_EQ(evens.str(), "2\n6\n8\n10\n");
}

TEST(ProcessNumbersTests, EmptyInput) {
	std::istringstream numbers{""};
	std::ostringstream odds;
	std::ostringstream evens;
	split_odd_even(numbers, odds, evens);
	EXPECT_EQ(odds.str(), "\n");
	EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, OddsWithNegative) {
	std::istringstream numbers{"7 -1 3 3"};
	std::ostringstream odds;
	std::ostringstream evens;
	split_odd_even(numbers, odds, evens);
	EXPECT_EQ(odds.str(), "-1 3 3 7 \n");
	EXPECT_EQ(evens.str(), "");
}

TEST(ProcessNumbersTests, EvensWithNegative) {
	std::istringstream numbers{"8 0 -4 2"};
	std::ostringstream odds;
	std::ostringstream evens;
	split_odd_even(numbers, odds, evens);
	EXPECT_EQ(odds.str(), "\n");
	EXPECT_EQ(evens.str(), "-4\n0\n2\n8\n");
}

TEST(ProcessNumbersTests, PreservesDuplicates) {
	std::istringstream numbers{"5 2 5 -2 2 -2 5"};
	std::ostringstream odds;
	std::ostringstream evens;
	split_odd_even(numbers, odds, evens);
	EXPECT_EQ(odds.str(), "5 5 5 \n");
	EXPECT_EQ(evens.str(), "-2\n-2\n2\n2\n");
}

TEST(ProcessNumbersTests, NegativeOddAndEven) {
	std::istringstream numbers{"-7 -2 -1 -8 0 3"};
	std::ostringstream odds;
	std::ostringstream evens;
	split_odd_even(numbers, odds, evens);
	EXPECT_EQ(odds.str(), "-7 -1 3 \n");
	EXPECT_EQ(evens.str(), "-8\n-2\n0\n");
}
