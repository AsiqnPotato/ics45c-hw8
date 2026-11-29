#include "compute_grades.hpp"

#include <sstream>
#include <string>
#include <iostream>

std::istream& operator>>(std::istream& in, Student& s) {
	std::string line;
	if (!std::getline(in, line)) {
		return in;
	}

	s = Student{};

	std::istringstream iss{line};
	if(!(iss >> s.last_name >> s.firstname)) {
		in.setstate(std::ios::failbit);
		return in;
	}

	int score = 0;
	while (iss >> score) {
		s.quiz.push_back(score);
	}

	return in;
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

std::ostream& operator<<(std::ostream& out, const Student& s) {
	out << s.last_name << ", " << s.first_name << " | quizzes:";
	for (int q : s.quiz) {
		out << ' ' << q;
	}

	out << " | hw:";
	for (int h : s.hw) {
		out << ' ' << h;
	}

	out << " | final: " << s.final_score;
	return out;
}

std::ostream& operator<<(std::ostream& out, const Gradebook& b) {
	for (const Student& s : b.students) {
		out << s << '\n';
	}
	return out;
}
}
