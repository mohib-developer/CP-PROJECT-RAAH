# RAAH - Career Planner

**RAAH** is a modular, console-based C++ Career Planning and Guidance System built to help students make informed academic and professional decisions. By analyzing a student's education level, interests, and current skill set, RAAH recommends best-fit careers, highlights missing skills, compares career paths side-by-side, and provides interactive step-by-step roadmaps with persistent progress tracking.

---

## Table of Contents

1. [Project Overview & Objectives](#project-overview--objectives)
2. [Key Features](#key-features)
3. [System Architecture & Team Contributions](#system-architecture--team-contributions)
4. [Supported Careers, Interests & Skills](#supported-careers-interests--skills)
5. [Recommendation Scoring Algorithm](#recommendation-scoring-algorithm)
6. [Data Persistence & Validation](#data-persistence--validation)
7. [Directory Structure](#directory-structure)
8. [Installation, Compilation & Execution](#installation-compilation--execution)
9. [Menu Walkthrough](#menu-walkthrough)

---

## Project Overview & Objectives

Choosing a career path without structured guidance can be overwhelming for students at the Matric, Intermediate, or University level. **RAAH - Career Planner** solves this problem in a lightweight terminal environment by offering:

- **Personalized Career Discovery:** Matches student profiles against 8 distinct career tracks using a deterministic weighted scoring model.
- **Actionable Skill Gap Insights:** Clearly separates existing strengths from skills that need development .
- **Structured Execution Plans:** Breaks each career down into a 5-step milestone roadmap with live progress bars.
- **Modular Software Design:** Demonstrates clean separation of concerns in C++ by splitting UI utilities, profile/file management, and career logic into independent header files integrated via `main.cpp`.

---

## Key Features

- **Student Profile Management:** Create, update, and display complete student profiles including name, education tier (`Matric`, `Intermediate`, `University`, `Other`), personal goal notes, multiple interests, and skills.
- **Interactive Interest Quiz:** An 8-question Yes/No diagnostic quiz that automatically appends newly discovered interest areas to the student's profile without duplicating existing entries.
- **Weighted Career Recommendations:** Scores and ranks all available careers using a selection-sort ranking engine and displays the top 5 matches alongside visual ASCII progress bars (` 60%`).
- **Skill Gap Analyzer:** Evaluates any chosen career against the user's current skill list and calculates an exact readiness percentage.
- **Side-by-Side Career Comparison:** Compares any two careers simultaneously across descriptions, match scores, and specific skills required to bridge the gap.
- **Interactive Roadmap & Progress Tracker:** Lets students commit to a target career roadmap, toggle individual steps between completed (`[x]`) and pending (`[ ]`), and monitor overall completion percentage.
- **Persistent File Storage (`raah_profile.txt`):** Automatically loads saved profiles on startup and saves updates on demand or exit, complete with corruption and bounds checking.
- **Pastel ANSI Terminal UI & Exception Handling:** Uses custom 256-color ANSI escape sequences for visual clarity and `try-catch` exception handling (`invalid_argument`, `out_of_range`, `runtime_error`) to prevent crashes on invalid inputs or damaged files.

---

## System Architecture & Team Contributions

The project follows a modular multi-file architecture where each team member developed a dedicated header module, all unified inside `main.cpp`:

| File / Module | Team Member | Role | Detailed Responsibilities |
| :--- | :--- | :--- | :--- |
| **`member1_ui.hpp`** | **Ehsan Ahmad** | **Member 1** *(UI & Input Validation)* | • Defined the pastel ANSI terminal color palette (`COL_PINK`, `COL_MINT`, `COL_YELLOW`, `COL_BLUE`, `COL_PURPLE`, `COL_PEACH`).<br>• Implemented formatted console helpers (`addCol`, `okMsg`, `errMsg`).<br>• Built the dynamic ASCII progress bar generator (`makeProgressBar`).<br>• Developed exception-safe input functions (`askInt`, `askLine`) using `stringstream` and `try-catch` blocks to reject non-numeric or out-of-range inputs. |
| **`member2_profile.hpp`** | **Mohib Ali** | **Member 2** *(Profile, Quiz & File I/O)* | • Designed the `Student` struct and master lists (`allInterests`, `allSkills`).<br>• Built duplicate-free multi-select menu helpers (`isInList`, `showChoices`, `pickItems`).<br>• Implemented `setupProfile` and the 8-question `doQuiz` module.<br>• Engineered persistent storage (`saveToFile`, `loadFromFile`) in `raah_profile.txt` with strict stream and bounds validation against corrupted files. |
| **`member3_careers.hpp`** | **Arslan Haider** | **Member 3** *(Career Engine & Roadmaps)* | • Designed the `Career` struct and populated the 8-career catalog (`careersList`) with descriptions, required skills, and 5-step plans.<br>• Implemented the weighted scoring algorithm (`getCareerScore`) and ranking view (`showRecommendations`).<br>• Built `showCareerInfo`, `showSkillGap`, `compareCareers`, and `showFullProfile`.<br>• Developed roadmap management functions (`setRoadmap`, `showRoadmap`, `toggleRoadmapStep`). |