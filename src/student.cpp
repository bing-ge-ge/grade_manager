#include "student.h"

#include<iostream>
#include<cstring>
#include<string>

Student::Student(int id,const std::string& name,const Score& score)
    :id(id), score(score) {
    // safe copy: most 19 world,end is '\0'
    strncpy_s(this->name, name.c_str(), sizeof(this->name) - 1);
    this->name[sizeof(this->name) - 1] = '\0';
}
Student::Student() :id(0),score() {
    memset(name, 0, sizeof(name));
}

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
    return std::string(name);
}

Score Student::get_score() const {
    return score;
}

// Calculate the total student score by calling the totla calculation function from Score class
double Student::calculate_student_sum()const {
    return score.calculate_total();
}

// Calculates the student's average score by calling the average calculation function from the Score class.
double Student::calculate_student_avg()const {
    return score.calculate_avg();
}