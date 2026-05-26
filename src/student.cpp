#include<iostream>
#include "../include/student.h"

Student::Student(int id, std::string name, Score score)
    :id(id), name(name), score(score) {
}
Student::Student() :Student(0, "", Score()) {}

void Student::set_chinese(double c) {
    score.chinese = c;
}
void Student::set_math(double m) {
    score.math = m;
}
void Student::set_english(double e) {
    score.english = e;
}

int Student::get_id() const {
    return id;
}

std::string Student::get_name() const {
    return name;
}

Score Student::get_score() const {
    return score;
}