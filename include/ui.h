#pragma once
#include<string>
class UI {
public:
    // 清屏
    static void clear();

    static void show_menu();

    static void pause();

    static void info(const std::string& msg);

    static void error(const std::string& msg);

    static void tip(const std::string& msg);
};