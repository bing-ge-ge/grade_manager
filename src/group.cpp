#include "group.h"

#include<vector>
#include<unordered_map>

void Group::add_student(const Student& student) {
    students.push_back(student);
    // The new element is at the end, so its index is size()-1
    size_t idx = students.size() - 1;
    id_index[student.get_id()] = idx;
}

    // Rebuild the student vector index
void Group::rebuild_index() {
    id_index.clear();
    for (size_t i = 0;i < students.size();++i) {
        id_index[students[i].get_id()] = i;
    }
}

const std::vector<Student>& Group::get_students() const {
    return students;
}
std::vector<Student>& Group::get_students() {
    return students;
}

void Group::clear_all() {
    students.clear();
}

bool Group::delete_student_info(int student_id) {
    for (auto it = students.begin();it != students.end();++it) {
        if (it->get_id() == student_id) {
            students.erase(it);
            return true;
        }
    }
    return false;
}

int Group::find_student_info(int student_id) const {
    auto it = id_index.find(student_id);
    if (it != id_index.end()) {
        return static_cast<int>(it->second);
    }
    return -1;          // no find
}

bool Group::update_student_score(int index, double chinese, double math, double english) {
    if (index<0 || index>students.size()) {
        return false;
    }
    students[index].set_chinese(chinese);
    students[index].set_math(math);
    students[index].set_english(english);

    return true;
}

std::vector<char> Group::serialize_all() const {
    std::vector<char> buffer;

    for (const auto& stu : students) {
        const char* p = (const char*)&stu;
        buffer.insert(buffer.end(), p, p + sizeof(Student));
    }

    return buffer;
}
void Group::deserialize_all(const std::vector<char>& buf) {
    students.clear();

    for (size_t i = 0;i < buf.size();i += sizeof(Student)) {
        Student stu;
        memcpy(&stu, &buf[i], sizeof(Student));
        students.push_back(stu);
    }
}