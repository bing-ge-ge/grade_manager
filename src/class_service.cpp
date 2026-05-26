#include "../include/class_service.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<sstream>

static std::string double_to_str(double num);

std::string ClassService::pad(const std::string& s, int width) {
    int len = 0;

    for (int i = 0; i < s.size();) {
        unsigned char c = static_cast<unsigned char>(s[i]);
        if (c >= 0xF0) {       // 4字节字符
            len += 2;
            i += 4;
        } else if (c >= 0xE0) { // 3字节 UTF-8 中文
            len += 2;
            i += 3;
        } else if (c >= 0xC0) { // 2字节
            len += 2;
            i += 2;
        } else {                // 英文/数字 1字节
            len += 1;
            i += 1;
        }
    }


    int pad_spaces = width - len;
    if (pad_spaces < 0) {
        pad_spaces = 0;
    }
    return s + std::string(pad_spaces, ' ');
}
// 打印表头
void ClassService::print_header() {
    std::cout << pad("学号", 12)
        << pad("姓名", 12)
        << pad("语文", 12)
        << pad("数学", 12)
        << pad("英语", 12) << std::endl;
}

void ClassService::print_one_students(const Student& stu) {
    Score s = stu.get_score();
    std::string id = std::to_string(stu.get_id());
    std::string name = stu.get_name();
    std::string chinese = double_to_str(s.get_chinese());
    std::string math = double_to_str(s.get_math());
    std::string english = double_to_str(s.get_english());

    std::cout << pad(id, 12)
        << pad(name, 12)
        << pad(chinese, 12)
        << pad(math, 12)
        << pad(english, 12) << std::endl;    
}

void ClassService::print_all_students(const ClassGroup& cls) {
    std::cout << std::string(25, '=') << " 学生成绩 " << std::string(25, '=') << std::endl;
    
    ClassService::print_header();
    std::cout <<std::string(60,'-') << std::endl;
    for (const auto& s : cls.get_students()) {
        ClassService::print_one_students(s);
    }
    std::cout <<std::string(60,'-') << std::endl;
}

// 工具函数实现
// double 类型转 string 类型 保留2位小数
std::string double_to_str(double num) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << num;
    return oss.str();
}


void ClassService::input_student_info(ClassGroup& cls) {
    int id;
    std::string name;
    double chinese = 0.0, math = 0.0, english = 0.0;

    std::cout << "请输入学号：";
    while (!(std::cin >> id)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "输入无效，请输入数字学号：";
    }

    std::cout << "请输入姓名：";
    std::cin.ignore();
    std::getline(std::cin, name);

    std::cout << "请输入语文成绩：";
    while (!(std::cin >> chinese)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "输入无效，请输入数字成绩：";
    }

    std::cout << "请输入数学成绩：";
    while (!(std::cin >> math)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "输入无效，请输入数字成绩：";
    }

    std::cout << "请输入英语成绩：";
    while (!(std::cin >> english)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "输入无效，请输入数字成绩：";
    }

    Student stu = { id,name,Score(chinese,math,english) };
    cls.add_student(stu);       // 录入学生信息，同步添加到班级中

    std::cout << "学生信息录入成功！" << std::endl;
}

void ClassService::remove_student_info(ClassGroup& cls) {
    if (cls.get_students().empty()) {
        std::cout << "当前暂无学生数据，无法删除！" << std::endl;
        return;
    }

    int del_id;
    std::cout << "请输入要删除学生的学号：";
    while (!(std::cin >> del_id)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "输入无效，请输入数字学号：";
    }

    bool ret = cls.delete_student_info(del_id);

    if (ret) {
        std::cout << "学号 " << del_id << " 的学生已删除！" << std::endl;
    }
    else {
        std::cout << "未找到该学号学生，删除失败！" << std::endl;
    }
}

void ClassService::query_student_info(ClassGroup& cls) {
    if (cls.get_students().empty()) {
        std::cout << "当前暂无学生数据！" << std::endl;
        return;
    }

    int query_id;
    std::cout << "请输入要查询学生的学号：";
    while (!(std::cin >> query_id)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "输入无效，请输入数字学号：";
    }

    int index = cls.find_student_info(query_id);

    if (index == -1) {
        std::cout << "未找到该学生！" << std::endl;
    } else {
        // 通过下标获取学生并打印
        const Student& stu = cls.get_students()[index];
        print_header();
        print_one_students(stu);
    }
}

void ClassService::modify_student_score(ClassGroup& cls) {
    if (cls.get_students().empty()) {
        std::cout << "暂无学生数据！" << std::endl;
        return;
    }

    int modify_id;
    std::cout << "Pleae enter student ID to modify the score:";
    while (!(std::cin >> modify_id)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "输入无效，请输入数字学号：";
    }

    // Finds the student index by calling find_student_info.
    int index = cls.find_student_info(modify_id);
    if (index == -1) {
        std::cout << "Student not found" << std::endl;
        return;
    }

    double cn, math, eng;
    std::cout << "Please enter the new Chinese score: ";
    while (!(std::cin >> cn)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "Invalid input, please enter a number: ";
    }

    std::cout << "Please enter the new math score: ";
    while (!(std::cin >> math)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "invalid inout, please enter a number: ";
    }

    std::cout << "Please enter the new english score: ";
    while (!(std::cin >> eng)) {
        std::cin.clear();       // 清除错误的状态标记
        std::cin.ignore(1024, '\n');        // 清空缓冲区直到换行
        std::cout << "Invalid input, please enter a number: ";
    }

    bool ok = cls.update_student_score(index, cn, math, eng);

    if (ok) {
        std::cout << "Score update succeeded." << std::endl;
    }
    else {
        std::cout << "Score update failded." << std::endl;
    }

}