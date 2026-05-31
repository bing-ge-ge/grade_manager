#include <iostream>
#include <vector>
#include <string>
#include<cstdlib>

#include "../include/class_service.h"
#include "../include/file_service.h"
#include "../include/ui.h"

// ===================== 基础设施层 + 表示层（主函数）=====================
int main() {
    
    // 1. 创建班级对象（聚合根）
    ClassGroup class1;
    std::string filename = "../data/group.bin";
    FileService::load_class_group(class1, filename);

    while (true) {
        UI::clear();
        UI::show_menu();

        int choice = 0;
        while (!(std::cin >> choice)) {
            // 输入错误先提示
            std::cin.clear();
            std::cin.ignore(1024, '\n');

            UI::info("\nInvalid input. Please enter a number option!");
            UI::pause();

            UI::clear();
            UI::show_menu();
        }

        switch (choice) {
        case 0:
            FileService::save_class_group(class1, filename);
            UI::info("Exit Program");
            return 0;
        case 1:
            ClassService::input_student_info(class1);
            UI::pause();
            break;
        case 2:
            ClassService::remove_student_info(class1);
            UI::pause();
            break;
        case 3:
            ClassService::query_student_info(class1);
            UI::pause();
            break;
        case 4:
            ClassService::modify_student_score(class1);
            UI::pause();
            break;
        case 5:
            ClassService::sort_by_total(class1);
            UI::pause();
            break;
        case 9:
            ClassService::print_all_students(class1);
            UI::pause();
            break;
        default:
            UI::error("Invalid Operand!");
            UI::pause();
            break;
        }

    }

    // 程序正常结束
    return 0;
}