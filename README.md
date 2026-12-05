# CP-PROJECT-RAAH
#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <algorithm>
#include <limits>
using namespace std;

struct Career {
    string name, description;
    vector<string> skills;
    vector<string> roadmap;
};
struct Student {
    string name, education;
    vector<string> interests, skills;
    vector<int> completed;
    int selectedCareer = -1;
};

const vector<string> interestOptions = {
    "Technology", "Mathematics", "Design", "Communication", "Business",
    "Science", "Helping People", "Writing", "Problem Solving", "Teaching"
};
const vector<string> skillOptions = {
    "Programming", "Mathematics", "Problem Solving", "Communication", "Design",
    "Writing", "Research", "Teamwork", "Data Analysis", "Planning",
    "Creativity", "Basic Computer Skills"
};
const vector<Career> careers = {
    {"Software Developer", "Build software and applications.",
     {"Programming", "Problem Solving", "Teamwork", "Basic Computer Skills"},
     {"Learn C++ fundamentals", "Practice functions and arrays", "Build a small application", "Learn Git basics", "Create a portfolio project"}},
    {"Data Analyst", "Study data to support decisions.",
     {"Mathematics", "Data Analysis", "Problem Solving", "Research"},