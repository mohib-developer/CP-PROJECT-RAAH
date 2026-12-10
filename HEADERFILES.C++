
#ifndef MEMBER2_PROFILE_HPP
#define MEMBER2_PROFILE_HPP

#include <algorithm>
#include <fstream>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>
#include <string>
#include <vector>

using namespace std;

struct Student {
    string name;
    string education;
    string edu;
    string note;
    vector<string> interests;
    vector<string> skills;
    vector<int> completed;
    vector<int> doneSteps;
    int careerIdx = -1;
};

struct Career {
    string name;
    string description;
    vector<string> skills;
    vector<string> roadmap;
};

const vector<string> allInterests = {
    "Technology", "Mathematics", "Design", "Communication", "Business",
    "Science", "Helping People", "Writing", "Problem Solving", "Teaching"
};

const vector<string> allSkills = {
    "Programming", "Mathematics", "Problem Solving", "Communication", "Design",
    "Writing", "Research", "Teamwork", "Data Analysis", "Planning",
    "Creativity", "Basic Computer Skills", "Teaching"
};

const vector<string> interestOptions = allInterests;
const vector<string> skillOptions = allSkills;

inline bool isInList(const vector<string>& vec, const string& target) {
    for (const string& item : vec) {
        if (item == target) return true;
    }
    return false;
}

#endif








const vector<Career> careers = {
    {"Software Developer", "Build software and applications.",
     {"Programming", "Problem Solving", "Teamwork", "Basic Computer Skills"},
     {"Learn C++ fundamentals", "Practice functions and arrays", "Build a small application", "Learn Git basics", "Create a portfolio project"}},
    {"Data Analyst", "Study data to support decisions.",
     {"Mathematics", "Data Analysis", "Problem Solving", "Research"},
     {"Learn spreadsheet basics", "Study descriptive statistics", "Practice data cleaning", "Create charts", "Complete a sample data project"}},
    {"UI/UX Designer", "Design accessible and useful interfaces.",
     {"Design", "Creativity", "Communication", "Research"},
     {"Learn design principles", "Study user needs", "Sketch wireframes", "Create a clickable prototype", "Test with users"}},
    {"Cybersecurity Analyst", "Help protect computer systems and information.",
     {"Basic Computer Skills", "Problem Solving", "Research", "Communication"},
     {"Learn computer networking basics", "Study online safety", "Learn operating system basics", "Practice defensive security labs", "Document a security awareness project"}},
    {"Business Analyst", "Understand business problems and suggest improvements.",
     {"Communication", "Data Analysis", "Planning", "Problem Solving"},
     {"Learn business process basics", "Practice spreadsheet analysis", "Gather sample requirements", "Draw process diagrams", "Present an improvement proposal"}},
    {"Science Research Assistant", "Support research and experiments.",
     {"Research", "Mathematics", "Writing", "Teamwork"},
     {"Practice scientific reading", "Learn research ethics", "Study basic statistics", "Summarize a research paper", "Prepare a sample research report"}},
    {"Technical Writer", "Explain technical information clearly.",
     {"Writing", "Communication", "Research", "Basic Computer Skills"},
     {"Practice clear writing", "Learn documentation structure", "Write a user guide", "Review accessibility", "Build a writing portfolio"}},
    {"Education Technology Specialist", "Create useful digital learning resources.",
     {"Teaching", "Communication", "Creativity", "Planning"},
     {"Explore learning design", "Plan a short lesson", "Create learning materials", "Collect learner feedback", "Improve a sample lesson"}}
};
