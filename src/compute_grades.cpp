#include "compute_grades.hpp"

#include <sstream>
#include <string>
#include <iostream>
#include <algorithm>
#include <cmath>
#include <numeric>
#include <stdexcept>
#include <tuple>
#include <iomanip>
#include <ostream>


namespace {

bool is_outside_0_to_100(int score) {
	return score < 0 || score > 100;
}

std::string to_letter_grade(int score) {
	if (score >= 97) return "A+";
	if (score >= 93) return "A";
	if (score >= 90) return "A-";
	if (score >= 87) return "B+";
	if (score >= 83) return "B";
	if (score >= 80) return "B-";
	if (score >= 77) return "C+";
	if (score >= 73) return "C";
	if (score >= 70) return "C-";
	if (score >= 67) return "D+";
	if (score >= 63) return "D";
	if (score >= 60) return "D-";
	return "F";
}

int round_to_int(double val) {
	return static_cast<int>(std::floor(val + 0.5));
}

}

void Student::validate() const {
	const auto bad_quiz = std::find_if(quiz.begin(), quiz.end(), is_outside_0_to_100);
	if (bad_quiz != quiz.end()) {
		throw std::domain_error("Error: invalid percentage " + std::to_string(*bad_quiz));
	}

	const auto bad_hw = std::find_if(hw.begin(), hw.end(), is_outside_0_to_100);
	if (bad_hw != hw.end()) {
		throw std::domain_error("Error: invalid percentage " + std::to_string(*bad_hw));
	}

	if (final_score < 0.0 || final_score > 100.0) {
		const int bad_final = static_cast<int>(std::round(final_score));
		throw std::domain_error("Error: invalid percentage " + std::to_string(bad_final));
	}
}

void Student::compute_quiz_avg() {
	if (quiz.empty()) {
		quiz_avg = 0.0;
		return;
	}

	const double sum = std::accumulate(quiz.begin(), quiz.end(), 0.0);
	if (quiz.size() >= 2) {
		const auto lowest = std::min_element(quiz.begin(), quiz.end());
		quiz_avg = (sum - static_cast<double>(*lowest)) / static_cast<double>(quiz.size() - 1);
	} else {
		quiz_avg = sum / static_cast<double>(quiz.size());
	}
}

void Student::compute_hw_avg() {
	if (hw.empty()) {
		hw_avg = 0.0;
		return;
	}

	const double sum = std::accumulate(hw.begin(), hw.end(), 0.0);
	hw_avg = sum / static_cast<double>(hw.size());
}

void Student::compute_course_score() {
	const double weighted = (0.40 * quiz_avg) + (0.30 * hw_avg) + (0.30 * final_score);
	course_score = static_cast<int>(std::floor(weighted + 0.5));
	course_grade = to_letter_grade(course_score);
}

void Student::compute_grade() {
	compute_quiz_avg();
	compute_hw_avg();
	compute_course_score();
}

std::strong_ordering Student::operator<=>(const Student& other) const {
	return std::tie(last_name, first_name) <=> std::tie(other.last_name, other.first_name);
}

bool Student::operator==(const Student& other) const {
	return (*this <=> other) == 0;
}

void Gradebook::validate() const {
	std::for_each(students.begin(), students.end(), [](const Student& s) { s.validate(); });
}

void Gradebook::compute_grades() {
	std::for_each(students.begin(), students.end(), [](Student& s) { s.compute_grade(); });
}

void Gradebook::sort() {
	std::sort(students.begin(), students.end());
}

std::istream& operator>>(std::istream& in, Gradebook& b) {
	b.students.clear();

	Student s;
	while (in >> s) {
		b.students.push_back(s);
	}

	if (in.eof()) {
		in.clear(std::ios::eofbit);
	}

	return in;
}

std::istream& operator>>(std::istream& in, Student& s) {
	s = Student{};
	s.first_name = "Missing";
	s.last_name = "Name";

	bool read_line = false;
	bool name_seen = false;
	std::string line;

	while (std::getline(in, line)) {
		if (!line.empty() && line.back() == '\r') {
			line.pop_back();
		}

		if (line.empty()) {
			if (read_line) {
				break;
			}
			continue;
		}

		read_line = true;
		std::istringstream iss{line};
		std::string keyword;
		if(!(iss >> keyword)) {
			continue;
		}

		if (keyword == "Name") {
			name_seen = true;
			std::string first;
			if (iss >> first) {
				s.first_name = first;
				std::string rest;
				std::getline(iss >> std::ws, rest);
				if(!rest.empty()) {
					s.last_name = rest;
				} else {
					s.last_name.clear();
				}
			}
		} else if (keyword == "Quiz") {
			s.quiz.clear();
			int score = 0;
			while (iss >> score) {
				s.quiz.push_back(score);
			}
		} else if (keyword == "HW") {
			s.hw.clear();
			int score = 0;
			while (iss >> score) {
				s.hw.push_back(score);
			}
		} else if (keyword == "Final") {
			double score = 0.0;
			if (iss >> score) {
				s.final_score = score;
			}
		}
	}

	if (!read_line) {
		in.setstate(std::ios::failbit);
		return in;
	}

	if (!name_seen) {
		s.first_name = "Missing";
		s.last_name = "Name";
	}

	return in;
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
	std::for_each(b.students.begin(), b.students.end(), [&out](const Student& s) { out << s << '\n'; });
	return out;
}

std::ostream& operator<<(std::ostream& out, const Student& s) {
	const int hw_display = round_to_int(s.hw_avg);
	const int qz_display = round_to_int(s.quiz_avg);
	const int final_display = round_to_int(s.final_score);

	out << std::left << std::setw(8) << "Name:" << s.first_name << ' ' << s.last_name << '\n'
		<< std::left << std::setw(8) << "HW Ave:" << hw_display << '\n'
		<< std::left << std::setw(8) << "QZ Ave:" << qz_display << '\n'
		<< std::left << std::setw(8) << "Final:" << final_display << '\n'
		<< std::left << std::setw(8) << "Total:" << s.course_score << '\n'
		<< std::left << std::setw(8) << "Grade:" << s.course_grade << '\n';
	return out;
}
