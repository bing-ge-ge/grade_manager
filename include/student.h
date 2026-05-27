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

    // Calculate student sum call calculate score total from class Score
    // Calculate the total student score by calling the totla calculation function from Score class
    double calculate_student_sum()const;

    // Calculates the student's average score by calling the average calculation function from the Score class.
    double calculate_student_avg()const;
};