// ===================== 应用层（DDD：应用服务，协调业务）=====================
#pragma once
#include "../include/class_group.h"
class ClassService {
public:
    // 打印成绩信息
    static std::string pad(const std::string& s, int width);
    static void print_header();
    static void print_one_students(const Student& stu);
    static void print_all_students(const ClassGroup& cls);

    // 录入学生成绩信息
    static void input_student_info(ClassGroup& cls);

    // Delete student information by student ID
    static void remove_student_info(ClassGroup& cls);

    // Find student information by student ID
    static void query_student_info(ClassGroup& cls);

    // Modify student score by student ID
    static void modify_student_score(ClassGroup& cls);
};