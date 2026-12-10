#ifndef MEMBER1_UI_HPP
#define MEMBER1_UI_HPP

#include <iostream>
#include <string>
#include <sstream>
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

inline string addCol(const string& c, const string& s) {
    return c + s + COL_RESET;
}

inline void errMsg(const string& m) {
    cout << addCol(COL_PEACH, "  [!] " + m) << endl;
}

inline void okMsg(const string& m) {
    cout << addCol(COL_MINT, "  [+] " + m) << endl;
}

// draws a simple bar like [###.......] 30%
inline string makeProgressBar(int done, int total) {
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
inline int askInt(const string& q, int lo, int hi) {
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

inline string askLine(const string& q) {
    cout << addCol(COL_BLUE, q);
    string s;
    if (!getline(cin, s)) {
        throw runtime_error("Could not read text.");
    }
    return s;
}

#endif
