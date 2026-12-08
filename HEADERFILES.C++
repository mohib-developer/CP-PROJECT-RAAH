#ifndef MEMBER2_PROFILE_HPP
#define MEMBER2_PROFILE_HPP

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>
#include <stdexcept>

using namespace std;

struct Student {
    string name;
    string edu;
    string note;
    vector<string> interests;
    vector<string> skills;
    vector<int> doneSteps;
    int careerIdx = -1;
};

const vector<string> allInterests = {
    "Technology", "Mathematics", "Design", "Communication", "Business",
    "Science", "Helping People", "Writing", "Problem Solving", "Teaching"
};

const vector<string> allSkills = {
    "Programming", "Mathematics", "Problem Solving", "Communication", "Design",
    "Writing", "Research", "Teamwork", "Data Analysis", "Planning",
    "Creativity", "Basic Computer Skills"
};

inline bool isInList(const vector<string>& vec, const string& target) {
    for (int i = 0; i < (int)vec.size(); i++) {
        if (vec[i] == target) return true;
    }
    return false;
}

#endif







