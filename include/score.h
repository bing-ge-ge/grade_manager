// ===================== 领域层（DDD核心：业务实体/值对象）=====================
#pragma once

#pragma pack(push,1)
class Score {
public:
    
    double chinese;    // 语文成绩
    double math;       // 数学成绩
    double english;     // 英语成绩

    Score(double c, double m, double e);
    Score();

    double get_chinese() const;
    double get_math() const;
    double get_english() const;

    double calculate_total() const;
    double calculate_avg() const;
};
#pragma pack(pop)