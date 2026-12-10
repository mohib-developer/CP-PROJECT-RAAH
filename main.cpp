#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <sstream>
#include <limits>
#include <stdexcept>

using namespace std;

// pastel colors for terminal
const string COL_PINK   = "\033[38;5;211m";
const string COL_MINT   = "\033[38;5;121m";
const string COL_YELLOW = "\033[38;5;229m";
const string COL_BLUE   = "\033[38;5;153m";
const string COL_PURPLE = "\033[38;5;183m";
const string COL_PEACH  = "\033[38;5;216m";
const string COL_RESET  = "\033[0m";

struct Student {
    string name;
    string edu;
    string note;
    vector<string> interests;
    vector<string> skills;
    vector<int> doneSteps;
    int careerIdx = -1;
};

struct Career {
    string title;
    string desc;
    vector<string> reqSkills;
    vector<string> plan;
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

string addCol(const string& c, const string& s) {
    return c + s + COL_RESET;
}

void errMsg(const string& m) {
    cout << addCol(COL_PEACH, "  [!] " + m) << endl;
}

void okMsg(const string& m) {
    cout << addCol(COL_MINT, "  [+] " + m) << endl;
}

// draws a simple bar like [###.......] 30%
string makeProgressBar(int done, int total) {
    int width = 10;
    if (total <= 0) {
        return "[..........] 0%";
    }
    int n = (done * width) / total;
    if (n < 0) n = 0;
    if (n > width) n = width;

    int per = (done * 100) / total;
    string res = "[";
    for (int i = 0; i < width; i++) {
        if (i < n) res += "#";
        else res += ".";
    }
    res += "] " + to_string(per) + "%";
    return res;
}

// reads integer safely and checks range
int askInt(const string& q, int lo, int hi) {
    while (true) {
        try {
            cout << addCol(COL_BLUE, q);
            string buf;
            if (!getline(cin, buf)) {
                throw runtime_error("Input stream closed.");
            }
            stringstream ss(buf);
            int val;
            char ch;
            if (!(ss >> val) || (ss >> ch)) {
                throw invalid_argument("Please type a number only.");
            }
            if (val < lo || val > hi) {
                throw out_of_range("Enter a number from " + to_string(lo) + " to " + to_string(hi) + ".");
            }
            return val;
        }
        catch (const exception& e) {
            errMsg(e.what());
        }
    }
}

string askLine(const string& q) {
    cout << addCol(COL_BLUE, q);
    string s;
    if (!getline(cin, s)) {
        throw runtime_error("Could not read text.");
    }
    return s;
}

bool isInList(const vector<string>& vec, const string& target) {
    for (int i = 0; i < (int)vec.size(); i++) {
        if (vec[i] == target) return true;
    }
    return false;
}

void showChoices(const vector<string>& list) {
    for (int i = 0; i < (int)list.size(); i++) {
        cout << "  " << addCol(COL_PURPLE, to_string(i + 1) + ".") << " " << list[i] << endl;
    }
}

vector<string> pickItems(const vector<string>& list, const string& label) {
    vector<string> picked;
    cout << endl << addCol(COL_PINK, label + " (0 to finish)") << endl;
    showChoices(list);

    while (true) {
        int c = askInt("Choice: ", 0, (int)list.size());
        if (c == 0) break;

        string item = list[c - 1];
        if (!isInList(picked, item)) {
            picked.push_back(item);
            cout << addCol(COL_MINT, "  Added: " + item) << endl;
        }
        else {
            cout << addCol(COL_YELLOW, "  Already added.") << endl;
        }
    }
    return picked;
}

void setupProfile(Student& st) {
    cout << endl << addCol(COL_PINK, "--- Create / Edit Profile ---") << endl;
    st.name = askLine("Your name: ");
    if (st.name == "") st.name = "Student";

    cout << addCol(COL_PURPLE, "1.") << " Matric  "
         << addCol(COL_PURPLE, "2.") << " Intermediate  "
         << addCol(COL_PURPLE, "3.") << " University  "
         << addCol(COL_PURPLE, "4.") << " Other" << endl;
    const vector<string> eduOpts = {"Matric", "Intermediate", "University", "Other"};
    st.edu = eduOpts[askInt("Education (1-4): ", 1, 4) - 1];

    st.note = askLine("Short goal note (optional): ");
    if (st.note == "") st.note = "Stay consistent.";

    st.interests = pickItems(allInterests, "Select interests");
    st.skills = pickItems(allSkills, "Select skills");
    st.careerIdx = -1;
    st.doneSteps.clear();
    okMsg("Profile updated.");
}

void doQuiz(Student& st) {
    cout << endl << addCol(COL_PINK, "--- Quick Interest Quiz ---") << endl;
    const vector<pair<string, string>> qs = {
        {"Do you like solving tech problems?", "Technology"},
        {"Do you enjoy working with numbers?", "Mathematics"},
        {"Do you like visual design work?", "Design"},
        {"Do you like explaining ideas to others?", "Communication"},
        {"Are you interested in business?", "Business"},
        {"Do you like science topics?", "Science"},
        {"Do you enjoy helping people learn?", "Teaching"},
        {"Do you like writing articles or notes?", "Writing"}
    };

    int yesCnt = 0;
    for (int i = 0; i < (int)qs.size(); i++) {
        cout << endl << "  " << addCol(COL_BLUE, qs[i].first) << endl;
        cout << "  " << addCol(COL_MINT, "1. Yes") << "   " << addCol(COL_PEACH, "2. No") << endl;
        int ans = askInt("Answer: ", 1, 2);
        if (ans == 1) {
            yesCnt++;
            if (!isInList(st.interests, qs[i].second)) {
                st.interests.push_back(qs[i].second);
            }
        }
    }
    okMsg("Quiz done (" + to_string(yesCnt) + " yes).");
}

void saveToFile(const Student& st, const string& fname = "raah_profile.txt") {
    ofstream fout(fname);
    if (!fout.is_open()) {
        throw runtime_error("Could not open " + fname + " to save.");
    }

    fout << st.name << "\n" << st.edu << "\n" << st.note << "\n";
    fout << st.interests.size() << "\n";
    for (int i = 0; i < (int)st.interests.size(); i++) {
        fout << st.interests[i] << "\n";
    }

    fout << st.skills.size() << "\n";
    for (int i = 0; i < (int)st.skills.size(); i++) {
        fout << st.skills[i] << "\n";
    }

    fout << st.careerIdx << "\n" << st.doneSteps.size() << "\n";
    for (int i = 0; i < (int)st.doneSteps.size(); i++) {
        fout << st.doneSteps[i] << "\n";
    }

    if (fout.bad()) {
        throw runtime_error("Problem occurred while writing file.");
    }
    okMsg("Saved to " + fname);
}

bool loadFromFile(Student& st, const string& fname = "raah_profile.txt") {
    ifstream fin(fname);
    if (!fin.is_open()) {
        return false;
    }

    Student temp;
    int cnt = 0;
    int numCareers = (int)careersList.size();

    if (!getline(fin, temp.name) || !getline(fin, temp.edu) || !getline(fin, temp.note)) {
        throw runtime_error("Header in profile file is damaged.");
    }

    if (!(fin >> cnt) || cnt < 0 || cnt > 100) {
        throw runtime_error("Invalid interests count in file.");
    }
    fin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < cnt; i++) {
        string x;
        if (!getline(fin, x)) throw runtime_error("Corrupt interest in file.");
        temp.interests.push_back(x);
    }

    if (!(fin >> cnt) || cnt < 0 || cnt > 100) {
        throw runtime_error("Invalid skills count in file.");
    }
    fin.ignore(numeric_limits<streamsize>::max(), '\n');
    for (int i = 0; i < cnt; i++) {
        string x;
        if (!getline(fin, x)) throw runtime_error("Corrupt skill in file.");
        temp.skills.push_back(x);
    }

    if (!(fin >> temp.careerIdx) || temp.careerIdx < -1 || temp.careerIdx >= numCareers) {
        throw runtime_error("Invalid career selection in file.");
    }

    if (!(fin >> cnt) || cnt < 0 || cnt > 100) {
        throw runtime_error("Invalid step count in file.");
    }
    for (int i = 0; i < cnt; i++) {
        int d;
        if (!(fin >> d) || (d != 0 && d != 1)) {
            throw runtime_error("Invalid step value in file.");
        }
        temp.doneSteps.push_back(d);
    }

    if (temp.careerIdx >= 0 && (int)temp.doneSteps.size() != (int)careersList[temp.careerIdx].plan.size()) {
        throw runtime_error("Roadmap length mismatch in file.");
    }
    if (temp.careerIdx == -1 && !temp.doneSteps.empty()) {
        throw runtime_error("Steps found when no career is chosen.");
    }

    st = temp;
    return true;
}

int getCareerScore(const Student& st, int idx) {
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

    for (int i = 0; i < (int)keyInterests[idx].size(); i++) {
        if (isInList(st.interests, keyInterests[idx][i])) {
            score += 2;
        }
    }
    return score;
}

void showRecommendations(const Student& st) {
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

int askCareerChoice() {
    cout << endl << addCol(COL_PURPLE, "--- Choose Career ---") << endl;
    vector<string> names;
    for (int i = 0; i < (int)careersList.size(); i++) {
        names.push_back(careersList[i].title);
    }
    showChoices(names);
    return askInt("Career number: ", 1, (int)careersList.size()) - 1;
}

void showCareerInfo() {
    int id = askCareerChoice();
    const Career& c = careersList[id];
    cout << endl << addCol(COL_PINK, c.title) << endl;
    cout << addCol(COL_YELLOW, "About: ") << c.desc << endl;
    cout << addCol(COL_BLUE, "Skills needed:") << endl;
    for (int i = 0; i < (int)c.reqSkills.size(); i++) {
        cout << "  " << addCol(COL_MINT, "* ") << c.reqSkills[i] << endl;
    }
}

void showSkillGap(const Student& st) {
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

void setRoadmap(Student& st) {
    st.careerIdx = askCareerChoice();
    int steps = (int)careersList[st.careerIdx].plan.size();
    st.doneSteps.assign(steps, 0);
    okMsg("Roadmap selected for " + careersList[st.careerIdx].title);
}

void showRoadmap(const Student& st) {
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

void toggleRoadmapStep(Student& st) {
    if (st.careerIdx < 0) {
        cout << addCol(COL_YELLOW, "  Select a roadmap first (option 5).") << endl;
        return;
    }
    showRoadmap(st);
    int num = askInt("Step to mark/unmark (0 to cancel): ", 0, (int)st.doneSteps.size());
    if (num != 0) {
        if (st.doneSteps[num - 1] == 0) st.doneSteps[num - 1] = 1;
        else st.doneSteps[num - 1] = 0;
        okMsg("Step updated.");
    }
}

void compareCareers(const Student& st) {
    cout << endl << addCol(COL_BLUE, "First career:") << endl;
    int c1 = askCareerChoice();
    cout << endl << addCol(COL_PURPLE, "Second career:") << endl;
    int c2 = askCareerChoice();

    int chosen[2] = {c1, c2};
    for (int k = 0; k < 2; k++) {
        const Career& c = careersList[chosen[k]];
        cout << endl << addCol(COL_PINK, c.title) << endl;
        cout << "  " << c.desc << endl;
        cout << "  " << addCol(COL_BLUE, "Score: ") << addCol(COL_MINT, to_string(getCareerScore(st, chosen[k]))) << endl;
        cout << "  " << addCol(COL_YELLOW, "Skills to learn: ");

        bool anyGap = false;
        for (int i = 0; i < (int)c.reqSkills.size(); i++) {
            if (!isInList(st.skills, c.reqSkills[i])) {
                cout << addCol(COL_PEACH, c.reqSkills[i]) << "  ";
                anyGap = true;
            }
        }
        if (!anyGap) cout << addCol(COL_MINT, "None");
        cout << endl;
    }
}

void showFullProfile(const Student& st) {
    cout << endl << addCol(COL_PINK, "--- Student Profile ---") << endl;
    cout << "  " << addCol(COL_BLUE, "Name:      ") << addCol(COL_MINT, st.name) << endl;
    cout << "  " << addCol(COL_BLUE, "Education: ") << st.edu << endl;
    cout << "  " << addCol(COL_BLUE, "Goal Note: ") << addCol(COL_YELLOW, st.note) << endl;

    cout << "  " << addCol(COL_PURPLE, "Interests: ");
    if (st.interests.empty()) cout << "None";
    for (int i = 0; i < (int)st.interests.size(); i++) {
        cout << st.interests[i];
        if (i + 1 < (int)st.interests.size()) cout << ", ";
    }
    cout << endl;

    cout << "  " << addCol(COL_PURPLE, "Skills:    ");
    if (st.skills.empty()) cout << "None";
    for (int i = 0; i < (int)st.skills.size(); i++) {
        cout << st.skills[i];
        if (i + 1 < (int)st.skills.size()) cout << ", ";
    }
    cout << endl;

    showRoadmap(st);
}

int main() {
    Student student;

    cout << endl << addCol(COL_PINK, "========================================") << endl
         << addCol(COL_PURPLE, "       RAAH - CAREER PLANNER") << endl
         << addCol(COL_PINK, "========================================") << endl << endl;

    try {
        if (loadFromFile(student)) {
            okMsg("Loaded profile for " + student.name);
        }
        else {
            cout << addCol(COL_YELLOW, "  No saved file found. Creating new profile.") << endl;
            setupProfile(student);
        }
    }
    catch (const exception& e) {
        errMsg("Load error: " + string(e.what()));
        cout << addCol(COL_YELLOW, "  Starting with a fresh profile.") << endl;
        setupProfile(student);
    }

    while (true) {
        try {
            cout << endl << addCol(COL_PURPLE, "=== MAIN MENU ===") << endl
                 << addCol(COL_PINK,   " 1.") << " Create / Update Profile" << endl
                 << addCol(COL_MINT,   " 2.") << " Career Suggestions" << endl
                 << addCol(COL_BLUE,   " 3.") << " Skill Gap" << endl
                 << addCol(COL_YELLOW, " 4.") << " Career Info" << endl
                 << addCol(COL_PINK,   " 5.") << " Select Roadmap" << endl
                 << addCol(COL_MINT,   " 6.") << " View Roadmap" << endl
                 << addCol(COL_BLUE,   " 7.") << " Update Progress" << endl
                 << addCol(COL_YELLOW, " 8.") << " Compare Careers" << endl
                 << addCol(COL_PINK,   " 9.") << " Interest Quiz" << endl
                 << addCol(COL_MINT,   "10.") << " View Profile" << endl
                 << addCol(COL_BLUE,   "11.") << " Save Profile" << endl
                 << addCol(COL_YELLOW, "12.") << " Load Profile" << endl
                 << addCol(COL_PEACH,  " 0.") << " Save and Exit" << endl;

            int choice = askInt("Enter choice: ", 0, 12);

            switch (choice) {
                case 1:
                    setupProfile(student);
                    break;
                case 2:
                    showRecommendations(student);
                    break;
                case 3:
                    showSkillGap(student);
                    break;
                case 4:
                    showCareerInfo();
                    break;
                case 5:
                    setRoadmap(student);
                    break;
                case 6:
                    showRoadmap(student);
                    break;
                case 7:
                    toggleRoadmapStep(student);
                    break;
                case 8:
                    compareCareers(student);
                    break;
                case 9:
                    doQuiz(student);
                    break;
                case 10:
                    showFullProfile(student);
                    break;
                case 11:
                    saveToFile(student);
                    break;
                case 12:
                    if (loadFromFile(student)) {
                        okMsg("Profile loaded.");
                    }
                    else {
                        cout << addCol(COL_YELLOW, "  No saved file found.") << endl;
                    }
                    break;
                case 0:
                    saveToFile(student);
                    cout << endl << addCol(COL_PINK, "  Thank you for using RAAH!") << endl << endl;
                    return 0;
            }
        }
        catch (const exception& e) {
            errMsg(e.what());
        }
    }
}
