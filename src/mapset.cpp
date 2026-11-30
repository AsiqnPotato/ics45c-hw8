#include "mapset.hpp"

#include <algorithm>
#include <cctype>
#include <iterator>
#include <map>
#include <ostream>
#include <set>
#include <string>
#include <istream>

std::string to_lowercase(const std::string& str) {
	std::string result;
	result.reserve(str.size());
	std::transform(str.begin(), str.end(), std::back_inserter(result),
				   [](unsigned char ch) { return static_cast<char>(std::tolower(ch)); });
	return result;
}

std::set<std::string> load_stopwords(std::istream& stopwords) {
	std::set<std::string> stop_set;
	std::transform(std::istream_iterator<std::string>(stopwords), std::istream_iterator<std::string>(),
				   std::inserter(stop_set, stop_set.end()), to_lowercase);
	return stop_set;
}

std::map<std::string, int> count_words(std::istream& document, const std::set<std::string>& stopwords) {
	std::map<std::string, int> raw_counts;
	std::for_each(std::istream_iterator<std::string>(document), std::istream_iterator<std::string>(),
				  [&raw_counts](const std::string& token) { ++raw_counts[to_lowercase(token)]; });
	
	std::map<std::string, int> filtered_counts;
	for (const auto& [word, count] : raw_counts) {
		if (!stopwords.contains(word)) {
			filtered_counts.emplace(word, count);
		}
	}
	return filtered_counts;
}

void output_word_counts(const std::map<std::string, int>& word_counts, std::ostream& output) {
	for (const auto& [word, count] : word_counts) {
		output << word << ' ' << count << '\n';
	}
}
