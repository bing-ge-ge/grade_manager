#include "../include/file_service.h"
#include<fstream>
#include<iostream>
#include<stdexcept>

bool FileService::save_to_file(const ClassGroup& class_group, const std::string& filename) {
    try {
        std::ofstream outfile(filename);
        if (!outfile.is_open()) {
            std::cout << "Cannot open the file! " << filename << std::endl;
            return false;
        }

        const auto& students = class_group.get_students();
        for (const auto& stu : students) {
            outfile << stu.get_id() << " "
                << stu.get_name() << " "
                << stu.get_score().get_chinese() << " "
                << stu.get_score().get_math() << " "
                << stu.get_score().get_english() << " " << std::endl;
        }

        outfile.close();
        return true;    
    }
    catch (...) {
        std::cout << "Save file error: exception occurred!" << std::endl;
        return false;
    }
}

bool FileService::load_from_file(ClassGroup& class_group, const std::string& filename) {
    try {
        std::ifstream infile(filename);
        if (!infile.is_open()) {
            std::cout << "Cannot open the file! " << filename << std::endl;
            return false;
        }

        class_group.clear_all();

        int id;
        std::string name;
        double chinese, math, english;
        while (infile >> id >> name >> chinese >> math >> english) {
            Score score(chinese, math, english);
            Student stu(id, name, score);
            class_group.add_student(stu);
        }

        infile.close();
        return true;
    }
    catch (...) {
        std::cout << "Load file error: exception occurred!" << std::endl;
        return false;
    }
}