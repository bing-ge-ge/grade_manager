#include "../include/ui_service.h"
#include<iostream>
#include<cstdlib>
#include<string>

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