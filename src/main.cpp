#include <iostream>
#include <vector>
#include <string>
#include<cstdlib>

#include "../include/biz_service.h"
#include "../include/data_service.h"
#include "../include/ui_service.h"

// ===================== 基础设施层 + 表示层（主函数）=====================
int main() {
    
    // 1. 创建班级对象（聚合根）
    Group class1;
    std::string filename = "../data/group.bin";
    Data::load_class_group(class1, filename);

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
            Data::save_class_group(class1, filename);
            UI::info("Exit Program");
            return 0;
        case 1:
            Biz::input_student_info(class1);
            UI::pause();
            break;
        case 2:
            Biz::remove_student_info(class1);
            UI::pause();
            break;
        case 3:
            Biz::query_student_info(class1);
            UI::pause();
            break;
        case 4:
            Biz::modify_student_score(class1);
            UI::pause();
            break;
        case 5:
            Biz::sort_by_total(class1);
            UI::pause();
            break;
        case 9:
            Biz::print_all_students(class1);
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