#pragma once
#include "../include/class_group.h"
#include<fstream>

class FileService {
public:
    static bool save_to_file(const ClassGroup& class_group, const std::string& filename);
    static bool load_from_file(ClassGroup& class_group, const std::string& filename);
};