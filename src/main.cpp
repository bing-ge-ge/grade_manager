#include <iostream>
#include <vector>
#include <string>

#include "../include/class_service.h"

void show_menu();

// ===================== 基础设施层 + 表示层（主函数）=====================
int main() {
    // 1. 创建班级对象（聚合根）
    ClassGroup class1;

    while (true) {
        show_menu();
        int choice = 0;
        std::cin >> choice;

        switch (choice) {
        case 0:
            std::cout << "程序退出！" << std::endl;
            return 0;
        case 1:
            ClassService::input_student_info(class1);
            break;
        case 9:
            ClassService::print_all_students(class1);
            break;
        default:
            std::cout << "操作数无效！" << std::endl;
            break;
        }

    }

    // 程序正常结束
    return 0;
}

// 菜单函数实现
void show_menu() {
    std::cout << std::string(21, '=') << " 学生成绩管理系统 " << std::string(21, '=') << std::endl;
    std::cout << "1. 录入学生信息" << std::endl;

    std::cout << "9. 显示所有学生成绩" << std::endl;
    std::cout << "0. 退出程序" << std::endl;
    std::cout << std::string(60, '=') << std::endl;
    std::cout << "请输入操作数字：";
}