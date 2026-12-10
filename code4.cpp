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

inline void saveToFile(const Student& st, const string& fname = "raah_profile.txt") {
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

inline bool loadFromFile(Student& st, int numCareers, const vector<int>& stepLens, const string& fname = "raah_profile.txt") {
    ifstream fin(fname);
    if (!fin.is_open()) {
        return false;
    }

    Student temp;
    int cnt = 0;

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

    if (temp.careerIdx >= 0 && (int)temp.doneSteps.size() != stepLens[temp.careerIdx]) {
        throw runtime_error("Roadmap length mismatch in file.");
    }
    if (temp.careerIdx == -1 && !temp.doneSteps.empty()) {
        throw runtime_error("Steps found when no career is chosen.");
    }

    st = temp;
    return true;
}

#endif
