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

bool ClassGroup::dalete_student_info(int student_id) {
    if (students.empty()) {
        return false;
    }

    for (auto it = students.begin();it != students.end();++it) {
        if (it->get_id() == student_id) {
            students.erase(it);
            return true;
        }
    }
    return false;
}