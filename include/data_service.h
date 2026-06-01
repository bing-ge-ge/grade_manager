#pragma once

#include<fstream>

class Group;

class Data {
public:
    static bool save_class_group(const Group& group, const std::string& filename);
    static bool load_class_group(Group& group, const std::string& filename);
};