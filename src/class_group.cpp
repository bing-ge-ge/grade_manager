#include "../include/class_group.h"

void ClassGroup::add_student(const Student& student) {
    students.push_back(student);
}

const std::vector<Student>& ClassGroup::get_students() const {
    return students;
}

void ClassGroup::clear_all() {
    students.clear();
}