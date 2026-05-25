#include<iostream>
#include "../include/student.h"

Student::Student(int id, std::string name, Score score)
    :id(id), name(name), score(score) {
}
Student::Student():Student(0,"",Score()){}

int Student::get_id() const {
    return id;
}

std::string Student::get_name() const {
    return name;
}

Score Student::get_score() const {
    return score;
}