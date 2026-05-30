#include <iostream>
#include <vector>
#include <string>
#include<cstdlib>

#include "../include/class_service.h"
#include "../include/file_service.h"

void show_menu();
void pause();

// ===================== 基础设施层 + 表示层（主函数）=====================
int main() {
    
    // 1. 创建班级对象（聚合根）
    ClassGroup class1;
    std::string filename = "../data/group.bin";
    FileService::load_class_group(class1, filename);

    while (true) {
        system("cls");      // 清屏
        show_menu();

        int choice = 0;
        while (!(std::cin >> choice)) {
            // 输入错误先提示
            std::cin.clear();
            std::cin.ignore(1024, '\n');

            std::cout << "\n输入无效,请输入数字选项!";
            pause();

            system("cls");      // 清屏
            show_menu();
        }

        switch (choice) {
        case 0:
            FileService::save_class_group(class1, filename);
            std::cout << "程序退出！" << std::endl;
            return 0;
        case 1:
            ClassService::input_student_info(class1);
            pause();
            break;
        case 2:
            ClassService::remove_student_info(class1);
            pause();
            break;
        case 3:
            ClassService::query_student_info(class1);
            pause();
            break;
        case 4:
            ClassService::modify_student_score(class1);
            pause();
            break;
        case 5:
            ClassService::sort_by_total(class1);
            pause();
            break;
        case 9:
            ClassService::print_all_students(class1);
            pause();
            break;
        default:
            std::cout << "操作数无效！" << std::endl;
            pause();
            break;
        }

    }

    // 程序正常结束
    return 0;
}

// 菜单函数实现
void show_menu() {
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

void pause() {
    std::cout << "\n按任意键继续……" << std::endl;
    std::cin.ignore(1024, '\n');
    std::cin.get();
}