#ifndef MEMBER3_CAREERS_HPP
#define MEMBER3_CAREERS_HPP

#include <iostream>
#include <string>
#include <vector>
#include <stdexcept>
#include "member1_ui.hpp"
#include "member2_profile.hpp"

using namespace std;

struct Career {
    string title;
    string desc;
    vector<string> reqSkills;
    vector<string> plan;
};

const vector<Career> careersList = {
    {"Software Developer", "Build software and apps.",
     {"Programming", "Problem Solving", "Teamwork", "Basic Computer Skills"},
     {"Learn C++ basics", "Practice loops, arrays and functions", "Build a small console app", "Learn Git basics", "Make a mini project"}},
    {"Data Analyst", "Study data to help decisions.",
     {"Mathematics", "Data Analysis", "Problem Solving", "Research"},
     {"Learn spreadsheets", "Study basic statistics", "Clean raw data", "Create charts", "Complete a sample analysis"}},
    {"UI/UX Designer", "Design user-friendly screens and apps.",
     {"Design", "Creativity", "Communication", "Research"},
     {"Learn design basics", "Study user needs", "Sketch wireframes", "Make a prototype", "Test with users"}},
    {"Cybersecurity Analyst", "Protect systems and data from threats.",
     {"Basic Computer Skills", "Problem Solving", "Research", "Communication"},
     {"Learn networking basics", "Study online safety", "Learn OS basics", "Practice security labs", "Write a safety guide"}},
    {"Business Analyst", "Analyze business needs and suggest solutions.",
     {"Communication", "Data Analysis", "Planning", "Problem Solving"},
     {"Learn business basics", "Practice spreadsheet work", "Collect requirements", "Draw process flow", "Make a proposal"}},
    {"Science Research Assistant", "Assist in experiments and research.",
     {"Research", "Mathematics", "Writing", "Teamwork"},
     {"Read research papers", "Learn research ethics", "Study basic stats", "Summarize a paper", "Write a short report"}},
    {"Technical Writer", "Write clear guides and documentation.",
     {"Writing", "Communication", "Research", "Basic Computer Skills"},
     {"Practice clear writing", "Learn doc structure", "Write a user guide", "Check clarity", "Build sample work"}},
    {"Education Technology Specialist", "Build digital tools and lessons for learning.",
     {"Teaching", "Communication", "Creativity", "Planning"},
     {"Learn lesson planning", "Make a short lesson", "Create study material", "Get student feedback", "Improve lesson"}}
};

inline vector<int> getPlanLengths() {
    vector<int> lens;
    for (int i = 0; i < (int)careersList.size(); i++) {
        lens.push_back((int)careersList[i].plan.size());
    }
    return lens;
}

inline int getCareerScore(const Student& st, int idx) {
    if (idx < 0 || idx >= (int)careersList.size()) {
        throw out_of_range("Career index is invalid.");
    }

    int score = 0;
    for (int i = 0; i < (int)careersList[idx].reqSkills.size(); i++) {
        if (isInList(st.skills, careersList[idx].reqSkills[i])) {
            score += 3;
        }
    }

    const vector<vector<string>> keyInterests = {
        {"Technology", "Problem Solving", "Mathematics"},
        {"Mathematics", "Science", "Problem Solving"},
        {"Design", "Helping People", "Technology"},
        {"Technology", "Problem Solving", "Science"},
        {"Business", "Communication", "Problem Solving"},
        {"Science", "Mathematics", "Writing"},
        {"Writing", "Communication", "Technology"},
        {"Teaching", "Helping People", "Technology"}
    };
