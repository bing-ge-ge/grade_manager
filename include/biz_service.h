// ===================== 应用层（DDD：应用服务，协调业务）=====================
#pragma once

#include<string>

class Group;

class Biz {
public:
    // 录入学生成绩信息
    static void input_student_info(Group& cls);

    // Delete student information by student ID
    static void remove_student_info(Group& cls);

    // Find student information by student ID
    static void query_student_info(Group& cls);

    // Modify student score by student ID
    static void modify_student_score(Group& cls);

    // Sort students by total score in descending order
    static void sort_by_total(Group& cls);

private:
    // Utility function: Safely read a numeric values with input validation
    static double read_double_safely(const std::string& prompt);
    static int read_int_safely(const std::string& prompt);
};