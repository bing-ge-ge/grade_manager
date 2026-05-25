// 班级聚合根（DDD：聚合根，管理学生集合）
#pragma once
#include<vector>
#include "../include/student.h"

class ClassGroup {
private:
    std::vector<Student> students;      // 学生集合

public:
    void add_student(const Student& student);

    const std::vector<Student>& get_students() const;

    
};