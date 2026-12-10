# Member 2 Module: Student Profile, Interest Quiz & File Persistence (`member2_profile.hpp`)

**Author:** Mohib Ali (Member 2)  
**Project:** RAAH - Career Planner  
**Dependencies:** `member1_ui.hpp` (for ANSI color formatting, status messages, and validated user input)

---

## Overview

`member2_profile.hpp` manages all student-centric data, interactive profile creation, diagnostic interest discovery, and persistent storage for **RAAH - Career Planner**. It defines the core `Student` data structure and ensures that user profiles, selected skills, interests, and roadmap progress can be safely saved to and restored from disk without data corruption.

---

## Key Components & Data Structures

### 1. `Student` Structure
Stores the complete state of an active user session:
- `name` (`string`): Student's full name (defaults to `"Student"` if left blank).
- `edu` (`string`): Current education level (`Matric`, `Intermediate`, `University`, or `Other`).
- `note` (`string`): Personal goal or motivational note (defaults to `"Stay consistent."`).
- `interests` (`vector<string>`): List of selected or quiz-discovered career interests.
- `skills` (`vector<string>`): List of technical and soft skills possessed by the student.
- `doneSteps` (`vector<int>`): Binary completion flags (`1` = completed, `0` = pending) for the active career roadmap.
- `careerIdx` (`int`): Index of the currently chosen career roadmap (`-1` if no roadmap is selected).

### 2. Master Reference Lists
- **`allInterests` (10 Categories):** `Technology`, `Mathematics`, `Design`, `Communication`, `Business`, `Science`, `Helping People`, `Writing`, `Problem Solving`, `Teaching`.
- **`allSkills` (12 Skills):** `Programming`, `Mathematics`, `Problem Solving`, `Communication`, `Design`, `Writing`, `Research`, `Teamwork`, `Data Analysis`, `Planning`, `Creativity`, `Basic Computer Skills`.

---

## Functions Breakdown

| Function | Purpose & Behavior |
| :--- | :--- |
| **`isInList(vec, target)`** | Linear search helper that checks whether a string already exists in a `vector<string>`, preventing duplicate interests or skills. |
| **`showChoices(list)`** | Displays a numbered list of options formatted with pastel purple indices. |
| **`pickItems(list, label)`** | Interactive multi-select loop allowing users to add multiple interests or skills until they enter `0`, alerting them if an item is already added. |
| **`setupProfile(st)`** | Guides the user through entering their name, education level (`1–4`), goal note, interests, and skills, while resetting any previous career roadmap selection. |
| **`doQuiz(st)`** | Runs an 8-question Yes/No interest quiz; for every `"Yes"` response, automatically adds the mapped interest to `st.interests` if not already present. |
| **`saveToFile(st, fname)`** | Serializes the complete `Student` profile and roadmap progress into `raah_profile.txt`, throwing a `runtime_error` if file creation or writing fails. |
| **`loadFromFile(st, numCareers, stepLens, fname)`** | Reads `raah_profile.txt` into a temporary `Student` object and runs strict validation before updating the live session. |

---

## File Persistence & Corruption Protection

`loadFromFile()` uses an atomic temporary-object pattern (`Student temp`) so that a damaged file never overwrites valid in-memory data. Before committing `st = temp`, it verifies:
1. **Header Integrity:** Ensures name, education, and goal note lines exist.
2. **Count Bounds:** Verifies interest and skill counts are valid integers within `0` to `100`.
3. **Career Index Range:** Confirms `careerIdx` is between `-1` and `numCareers - 1`.
4. **Step Values & Length:** Ensures every step flag is strictly `0` or `1`, and that the total number of saved steps matches the selected career's roadmap length (`stepLens[temp.careerIdx]`).

---

## Integration with Other Modules

- **Receives from `member1_ui.hpp`:** Uses `askInt()`, `askLine()`, `addCol()`, `okMsg()`, and terminal color constants.
- **Provides to `member3_careers.hpp`:** Supplies the `Student` struct and `isInList()` helper so the career engine can calculate skill/interest match scores, detect skill gaps, and update roadmap steps.
- **Connected in `main.cpp`:** Triggered on startup (`loadFromFile` / `setupProfile`), menu options `1` (Update Profile), `9` (Interest Quiz), `11` (Save Profile), `12` (Load Profile), and `0` (Save & Exit).
