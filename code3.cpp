#ifndef MEMBER2_PROFILE_HPP
#define MEMBER2_PROFILE_HPP

#include <iostream>
#include <string>
#include <vector>
#include <fstream>
#include <limits>
#include <stdexcept>
#include "member1_ui.hpp"

using namespace std;




inline void showChoices(const vector<string>& list) {
    for (int i = 0; i < (int)list.size(); i++) {
        cout << "  " << addCol(COL_PURPLE, to_string(i + 1) + ".") << " " << list[i] << endl;
    }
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

inline void setupProfile(Student& st) {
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