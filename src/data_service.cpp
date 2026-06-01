#include "data_service.h"

#include<fstream>
#include<iostream>
#include<stdexcept>
#include<vector>

#include "group.h"

bool Data::save_class_group(const Group& group, const std::string& filename) {
    try {
        std::ofstream ofs(filename,std::ios::binary);
        if (!ofs) {
            std::cout << "Cannot open the file! " << filename << std::endl;
            return false;
        }

        std::vector<char> buffer = group.serialize_all();
        ofs.write(buffer.data(), buffer.size());

        return true;    
    }
    catch (...) {
        std::cout << "Save file error: exception occurred!" << std::endl;
        return false;
    }
}

bool Data::load_class_group(Group& group, const std::string& filename) {
    try {
        std::ifstream ifs(filename,std::ios::binary);
        if (!ifs) {
            std::cout << "Cannot open the file! " << filename << std::endl;
            return false;
        }

        ifs.seekg(0, std::ios::end);
        size_t file_size = ifs.tellg();
        ifs.seekg(0, std::ios::beg);

        std::vector<char> buffer(file_size);
        ifs.read(buffer.data(), file_size);

        group.deserialize_all(buffer);
        return true;
    }
    catch (...) {
        std::cout << "Load file error: exception occurred!" << std::endl;
        return false;
    }
}