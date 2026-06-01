#include "biz_service.h"

#include<iostream>
#include<iomanip>
#include<string>
#include<sstream>
#include<algorithm>

#include "group.h"
#include "ui_service.h"

void Biz::input_student_info(Group& cls) {
    int id = read_int_safely("Pleae enter student ID:");

    std::string name;
    std::cout << "Please enter student name: ";
    std::cin.ignore();
    std::getline(std::cin, name);

    double chinese = read_double_safely("Please enter the chinese score: ");
    double math = read_double_safely("Please enter the math score: ");
    double english = read_double_safely("Please enter the english score: ");

    Student stu = { id,name,Score(chinese,math,english) };
    cls.add_student(stu);       // 录入学生信息，同步添加到班级中

    std::cout << "学生信息录入成功！" << std::endl;
}

void Biz::remove_student_info(Group& cls) {
    if (cls.get_students().empty()) {
        std::cout << "当前暂无学生数据，无法删除！" << std::endl;
        return;
    }

    int del_id = read_int_safely("Pleae enter student ID to delete the score:");

    bool ret = cls.delete_student_info(del_id);

    if (ret) {
        cls.rebuild_index();
        std::cout << "学号 " << del_id << " 的学生已删除！" << std::endl;
    }
    else {
        std::cout << "未找到该学号学生，删除失败！" << std::endl;
    }
}

void Biz::query_student_info(Group& cls) {
    if (cls.get_students().empty()) {
        std::cout << "当前暂无学生数据！" << std::endl;
        return;
    }

    int query_id = read_int_safely("Pleae enter student ID to find the score:");

    int index = cls.find_student_info(query_id);

    if (index == -1) {
        std::cout << "未找到该学生！" << std::endl;
    } else {
        // 通过下标获取学生并打印
        const Student& stu = cls.get_students()[index];
        UI::print_header();
        UI::print_one_students(stu);
    }
}

void Biz::modify_student_score(Group& cls) {
    if (cls.get_students().empty()) {
        std::cout << "暂无学生数据！" << std::endl;
        return;
    }

    int modify_id = read_int_safely("Pleae enter student ID to modify the score:");

    // Finds the student index by calling find_student_info.
    int index = cls.find_student_info(modify_id);
    if (index == -1) {
        std::cout << "Student not found" << std::endl;
        return;
    }

    double chinese = read_double_safely("Please enter the new chinese score: ");
    double math = read_double_safely("Please enter the new math score: ");
    double english = read_double_safely("Please enter the new english score: ");

    bool ok = cls.update_student_score(index, chinese, math, english);

    if (ok) {
        std::cout << "Score update succeeded." << std::endl;
    }
    else {
        std::cout << "Score update failded." << std::endl;
    }

}

// Sort students by total score in descending order
void Biz::sort_by_total(Group& cls) {
    auto& students = cls.get_students();

    std::sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) {
            return a.calculate_student_sum() > b.calculate_student_sum();
        });
    // Rebuild index after sorting
    cls.rebuild_index();
    std::cout << "\nDescending sort complement.\n";
    UI::print_all_students(cls);
}



// Utility function: Safely read a numeric values with input validation
double Biz::read_double_safely(const std::string& prompt) {
    double num;
    std::cout << prompt;
    while (!(std::cin >> num)) {
        std::cin.clear();       
        std::cin.ignore(1024, '\n');
        std::cout << "Invalid input, please enter a number: ";
    }
    return num;
}
int Biz::read_int_safely(const std::string& prompt) {
    int num;
    std::cout << prompt;
    while (!(std::cin >> num)) {
        std::cin.clear();       
        std::cin.ignore(1024, '\n');
        std::cout << "Invalid input, please enter a number: ";
    }
    return num;
}