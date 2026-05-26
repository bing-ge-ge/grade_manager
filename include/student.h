#pragma once
#include<string>

#include "../include/score.h"

class Student {
private:
    int id;             // 学生唯一ID
    std::string name;   // 姓名
    Score score;        // 成绩

public:
    // constructor
    Student(int id, std::string name, Score score);
    Student();

    void set_chinese(double c);
    void set_math(double m);
    void set_english(double e);

    int get_id() const;
    std::string get_name() const;
    Score get_score() const;
};