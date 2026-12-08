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
    };pe'
    for (int i = 0; i < (int)keyInterests[idx].size(); i++) {
        if (isInList(st.interests, keyInterests[idx][i])) {
            score += 2;
        }
    }
    return score;
}

inline void showRecommendations(const Student& st) {
    int maxScore = 18;
    int n = (int)careersList.size();
    vector<int> ids;
    vector<int> pts;

    for (int i = 0; i < n; i++) {
        ids.push_back(i);
        pts.push_back(getCareerScore(st, i));
    }

    // simple selection sort descending by score
    for (int i = 0; i < n; i++) {
        int best = i;
        for (int j = i + 1; j < n; j++) {
            if (pts[j] > pts[best]) {
                best = j;
            }
        }
        int tmpP = pts[i]; pts[i] = pts[best]; pts[best] = tmpP;
        int tmpI = ids[i]; ids[i] = ids[best]; ids[best] = tmpI;
    }

    cout << endl << addCol(COL_PINK, "--- Career Suggestions ---") << endl;
    cout << addCol(COL_YELLOW, "Note: Basic rule-based suggestions only.") << endl;

    int limit = (n < 5) ? n : 5;
    for (int i = 0; i < limit; i++) {
        cout << "  " << addCol(COL_PURPLE, to_string(i + 1) + ".") << " "
             << addCol(COL_MINT, careersList[ids[i]].title) << "  "
             << addCol(COL_BLUE, makeProgressBar(pts[i], maxScore))
             << " (" << pts[i] << "/" << maxScore << ")" << endl;
    }
}

inline int askCareerChoice() {
    cout << endl << addCol(COL_PURPLE, "--- Choose Career ---") << endl;
    vector<string> names;
    for (int i = 0; i < (int)careersList.size(); i++) {
        names.push_back(careersList[i].title);
    }
    showChoices(names);
    return askInt("Career number: ", 1, (int)careersList.size()) - 1;
}

inline void showCareerInfo() {
    int id = askCareerChoice();
    const Career& c = careersList[id];
    cout << endl << addCol(COL_PINK, c.title) << endl;
    cout << addCol(COL_YELLOW, "About: ") << c.desc << endl;
    cout << addCol(COL_BLUE, "Skills needed:") << endl;
    for (int i = 0; i < (int)c.reqSkills.size(); i++) {
        cout << "  " << addCol(COL_MINT, "* ") << c.reqSkills[i] << endl;
    }
}

inline void showSkillGap(const Student& st) {
    int id = askCareerChoice();
    const Career& c = careersList[id];
    cout << endl << addCol(COL_PURPLE, "--- Skill Gap: " + c.title + " ---") << endl;

    int haveCnt = 0;
    for (int i = 0; i < (int)c.reqSkills.size(); i++) {
        string sk = c.reqSkills[i];
        if (isInList(st.skills, sk)) {
            cout << "  " << addCol(COL_MINT, "[Have]  ") << sk << endl;
            haveCnt++;
        }
        else {
            cout << "  " << addCol(COL_PEACH, "[Learn] ") << sk << endl;
        }
    }
    cout << addCol(COL_BLUE, "Match: ") << makeProgressBar(haveCnt, (int)c.reqSkills.size()) << endl;
}

inline void setRoadmap(Student& st) {
    st.careerIdx = askCareerChoice();
    int steps = (int)careersList[st.careerIdx].plan.size();
    st.doneSteps.assign(steps, 0);
    okMsg("Roadmap selected for " + careersList[st.careerIdx].title);
}

inline void showRoadmap(const Student& st) {
    if (st.careerIdx < 0 || st.careerIdx >= (int)careersList.size()) {
        cout << addCol(COL_YELLOW, "  Select a roadmap first (option 5).") << endl;
        return;
    }

    const Career& c = careersList[st.careerIdx];
    cout << endl << addCol(COL_PINK, "--- Roadmap: " + c.title + " ---") << endl;

    int doneCnt = 0;
    for (int i = 0; i < (int)c.plan.size(); i++) {
        bool ok = (i < (int)st.doneSteps.size() && st.doneSteps[i] == 1);
        if (ok) {
            cout << "  " << addCol(COL_MINT, to_string(i + 1) + ". [x] " + c.plan[i]) << endl;
            doneCnt++;
        }
        else {
            cout << "  " << addCol(COL_BLUE, to_string(i + 1) + ". [ ] ") << c.plan[i] << endl;
        }
    }
    cout << addCol(COL_PURPLE, "Progress: ") << makeProgressBar(doneCnt, (int)c.plan.size())
         << " (" << doneCnt << "/" << c.plan.size() << ")" << endl;
}

inline void toggleRoadmapStep(Student& st) {
    if (st.careerIdx < 0) {
        cout << addCol(COL_YELLOW, "  Select a roadmap first (option 5).") << endl;
        return;
    }
