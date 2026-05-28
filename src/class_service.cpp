#include "../include/class_service.h"
#include<iostream>
#include<iomanip>
#include<string>
#include<sstream>
#include<algorithm>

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
        << pad("英语", 12)
        << pad("平均分",12)
        << pad("总分",12)
        << std::endl;
}

void ClassService::print_one_students(const Student& stu) {
    Score s = stu.get_score();
    std::string id = std::to_string(stu.get_id());
    std::string name = stu.get_name();
    std::string chinese = double_to_str(s.get_chinese());
    std::string math = double_to_str(s.get_math());
    std::string english = double_to_str(s.get_english());
    std::string stu_average = double_to_str(stu.calculate_student_avg());
    std::string stu_sum = double_to_str(stu.calculate_student_sum());

    std::cout << pad(id, 12)
        << pad(name, 12)
        << pad(chinese, 12)
        << pad(math, 12)
        << pad(english, 12)
        << pad(stu_average, 12)
        << pad(stu_sum, 12) << std::endl;
}

void ClassService::print_all_students(const ClassGroup& cls) {
    std::cout << std::string(37, '=') << " 学生成绩 " << std::string(37, '=') << std::endl;
    
    ClassService::print_header();
    std::cout <<std::string(84,'-') << std::endl;
    for (const auto& s : cls.get_students()) {
        ClassService::print_one_students(s);
    }
    std::cout <<std::string(84,'-') << std::endl;
}

// 工具函数实现
// double 类型转 string 类型 保留2位小数
std::string double_to_str(double num) {
    std::ostringstream oss;
    oss << std::fixed << std::setprecision(2) << num;
    return oss.str();
}


void ClassService::input_student_info(ClassGroup& cls) {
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

void ClassService::remove_student_info(ClassGroup& cls) {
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

void ClassService::query_student_info(ClassGroup& cls) {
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
        print_header();
        print_one_students(stu);
    }
}

void ClassService::modify_student_score(ClassGroup& cls) {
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
void ClassService::sort_by_total(ClassGroup& cls) {
    auto& students = cls.get_students();

    std::sort(students.begin(), students.end(),
        [](const Student& a, const Student& b) {
            return a.calculate_student_sum() > b.calculate_student_sum();
        });
    // Rebuild index after sorting
    cls.rebuild_index();
    std::cout << "\nDescending sort complement.\n";
    print_all_students(cls);
}



// Utility function: Safely read a numeric values with input validation
double ClassService::read_double_safely(const std::string& prompt) {
    double num;
    std::cout << prompt;
    while (!(std::cin >> num)) {
        std::cin.clear();       
        std::cin.ignore(1024, '\n');
        std::cout << "Invalid input, please enter a number: ";
    }
    return num;
}
int ClassService::read_int_safely(const std::string& prompt) {
    int num;
    std::cout << prompt;
    while (!(std::cin >> num)) {
        std::cin.clear();       
        std::cin.ignore(1024, '\n');
        std::cout << "Invalid input, please enter a number: ";
    }
    return num;
}