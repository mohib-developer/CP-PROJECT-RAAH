a#include <iostream>
#include <stdexcept>
#include "member1_ui.hpp"
#include "member2_profile.hpp"
#include "member3_careers.hpp"

using namespace std;

int main() {
    Student student;

    cout << endl << addCol(COL_PINK, "========================================") << endl
         << addCol(COL_PURPLE, "       RAAH - CAREER PLANNER") << endl
         << addCol(COL_PINK, "========================================") << endl << endl;

    try {
        if (loadFromFile(student, (int)careersList.size(), getPlanLengths())) {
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
                    if (loadFromFile(student, (int)careersList.size(), getPlanLengths())) {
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
