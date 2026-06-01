#pragma once

#include<string>
#include<sstream>

class Group;
class Student;

class UI {
public:
    // 清屏
    static void clear();

    static void show_menu();

    static void pause();

    static void info(const std::string& msg);

    static void error(const std::string& msg);

    static void tip(const std::string& msg);

    // 打印成绩信息
    static std::string pad(const std::string& s, int width);

    static void print_header();

    static void print_one_students(const Student& stu);

    static void print_all_students(const Group& cls);
};