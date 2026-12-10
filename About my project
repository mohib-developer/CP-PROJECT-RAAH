# Member 3 Module: Career Catalog, Scoring Engine, Skill Gap & Roadmaps (`member3_careers.hpp`)

**Author:** Arslan Haider (Member 3)  
**Project:** RAAH - Career Planner  
**Dependencies:** `member1_ui.hpp` (UI helpers, progress bars, color constants, input validation) and `member2_profile.hpp` (`Student` struct and `isInList` / `showChoices` helpers)

---

## Overview

`member3_careers.hpp` powers the career guidance and roadmap tracking engine of **RAAH - Career Planner**. It defines the `Career` structure and curated career catalog, calculates how well a student's skills and interests match each career, identifies skill gaps, enables side-by-side career comparisons, and lets users manage step-by-step learning roadmaps.

---

## Key Components & Data Structures

### 1. `Career` Structure
Represents a single career path with its guidance data and learning plan:
- `title` (`string`): Name of the career role.
- `desc` (`string`): Short summary of what the role involves.
- `reqSkills` (`vector<string>`): Core skills expected for the career.
- `plan` (`vector<string>`): Ordered 5-step learning roadmap for getting started.

### 2. Built-In Career Catalog (`careersList`)
Includes **8 career options**, each with a description, 4 required skills, and a 5-step roadmap:
1. **Software Developer**
2. **Data Analyst**
3. **UI/UX Designer**
4. **Cybersecurity Analyst**
5. **Business Analyst**
6. **Science Research Assistant**
7. **Technical Writer**
8. **Education Technology Specialist**

---

## Functions Breakdown

| Function | Purpose & Behavior |
| :--- | :--- |
| **`getPlanLengths()`** | Returns a `vector<int>` containing the number of roadmap steps for every career in `careersList`, used by profile file loading to verify step count consistency. |
| **`getCareerScore(st, idx)`** | Validates `idx` (throwing `out_of_range` if invalid) and computes a match score
