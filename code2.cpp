#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>
#include <stdexcept>


using namespace std;


const string COL_PURPLE = "\033[35m";
const string COL_PINK = "\033[95m";
const string COL_MINT = "\033[92m";
const string COL_YELLOW = "\033[93m";

int askInt(const string& prompt, int minValue, int maxValue);

inline string addCol(const string& color, const string& text) {
    return color + text + "\033[0m";
}

inline void showChoices(const vector<string>& list) {
    for (int i = 0; i < (int)list.size(); i++) {
        cout << "  " << addCol(COL_PURPLE, to_string(i + 1) + ".") << " " << list[i] << endl;
    }
}

inline bool isInList(const vector<string>& list, const string& item) {
    for (const string& value : list) {
        if (value == item) return true;
    }
    return false;
}

inline vector<string> pickItems(const vector<string>& list, const string& label) {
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

struct Student {
    string name;
    string edu;
    string note;
    vector<string> interests;
    vector<string> skills;
    int careerIdx;
    vector<int> doneSteps;
};

string askLine(const string& prompt);
extern const vector<string> allInterests;
extern const vector<string> allSkills;
void okMsg(const string& message);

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

inline void doQuiz(Student& st) {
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
