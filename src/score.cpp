#include "../include/score.h"

Score::Score(double c, double m, double e) :chinese(c), math(m), english(e) {}
Score::Score():Score(0.0,0.0,0.0){}

double Score::get_chinese() const {
    return chinese;
}

double Score::get_math() const {
    return math;
}

double Score::get_english() const {
    return english;
}

double Score::get_total() const {
    return chinese + math + english;
}

double Score::get_avg() const {
    return get_total() / 3.0;
}