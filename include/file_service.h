#pragma once
#include "../include/class_group.h"
#include<fstream>

class FileService {
public:
    static bool save_class_group(const ClassGroup& group, const std::string& filename);
    static bool load_class_group(ClassGroup& group, const std::string& filename);
};