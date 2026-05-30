// 班级聚合根（DDD：聚合根，管理学生集合）
#pragma once
#include<vector>
#include<unordered_map>
#include "../include/student.h"

class ClassGroup {
private:
    std::vector<Student> students;      // students array
    // Add ID -> vector Subscript Index
    std::unordered_map<int, size_t> id_index;

public:
    // Rebuild the student vector index
    void rebuild_index();
    
    void add_student(const Student& student);

    const std::vector<Student>& get_students() const;
    std::vector<Student>& get_students();

    // clear all studnets
    void clear_all();

    // Delete student information by student ID
    bool delete_student_info(int student_id);

    // Find student information by student ID
    int find_student_info(int student_id) const;

    // Update student score by student ID
    bool update_student_score(int index, double chinese, double math, double english);

    std::vector<char> serialize_all() const;
    void deserialize_all(const std::vector<char>& buf);
};