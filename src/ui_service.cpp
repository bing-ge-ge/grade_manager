#include "ui_service.h"
#include<iostream>
#include<cstdlib>
#include<string>
#include<iomanip>

#include "group.h"
#include "student.h"

static std::string double_to_str(double num);

// 清屏
void UI::clear() {
#ifdef _WIN32
    system("cls");
#else 
    system("clear");
#endif
}

void UI::show_menu() {
    std::cout << std::string(33, '=') << " 学生成绩管理系统 " << std::string(33, '=') << std::endl;
    std::cout << "1. 录入学生信息" << std::endl;
    std::cout << "2. 删除学生信息（根据学号）" << std::endl;
    std::cout << "3. 查询学生信息（根据学号）" << std::endl;
    std::cout << "4. 修改学生成绩（根据学号）" << std::endl;
    std::cout << "5. 排序学生成绩（根据总分）" << std::endl;

    std::cout << "9. 显示所有学生成绩" << std::endl;
    std::cout << "0. 退出程序" << std::endl;
    std::cout << std::string(84, '=') << std::endl;
    std::cout << "请输入操作数字：";
}

void UI::pause() {
    std::cout << "\n按任意键继续……" << std::endl;
    std::cin.ignore(1024, '\n');
    std::cin.get();
}

void UI::info(const std::string& msg) {
    std::cout << "Info: " << msg << std::endl;
}

void UI::error(const std::string& msg) {
    std::cout << "Error: " << msg << std::endl;
}

void UI::tip(const std::string& msg) {
    std::cout << "Tip: " << msg << std::endl;
}


std::string UI::pad(const std::string& s, int width) {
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
void UI::print_header() {
    std::cout << pad("学号", 12)
        << pad("姓名", 12)
        << pad("语文", 12)
        << pad("数学", 12)
        << pad("英语", 12)
        << pad("平均分",12)
        << pad("总分",12)
        << std::endl;
}

void UI::print_one_students(const Student& stu) {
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

void UI::print_all_students(const Group& cls) {
    std::cout << std::string(37, '=') << " 学生成绩 " << std::string(37, '=') << std::endl;
    
    UI::print_header();
    std::cout <<std::string(84,'-') << std::endl;
    for (const auto& s : cls.get_students()) {
        UI::print_one_students(s);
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