# Member 1 Module: Console UI, Progress Bar & Safe Input Validation (`member1_ui.hpp`)

**Author:** Ehsan Ahmad (Member 1)  
**Project:** RAAH - Career Planner  
**Dependencies:** Standard C++ headers (`<iostream>`, `<string>`, `<sstream>`, `<stdexcept>`)

---

## Overview

`member1_ui.hpp` provides visual styling, console feedback helpers, ASCII progress bars, and exception-safe input utilities used across **RAAH - Career Planner**.

By centralizing terminal colors and input validation in one header, it keeps the console interface clean, readable, and resilient against invalid user input.

## Key Components

### 1. Pastel ANSI Color Palette

Defines 256-color terminal escape sequences for consistent visual hierarchy:

- `COL_PINK`: Section titles, main banners, and primary prompts.
- `COL_MINT`: Success messages, completed items, and matched skills/scores.
- `COL_YELLOW`: Notes, warnings, and goal highlights.
- `COL_BLUE`: Input prompts, labels, and progress bars.
- `COL_PURPLE`: Menu headings and numbered list indices.
- `COL_PEACH`: Error alerts and skills to learn.
- `COL_RESET`: Resets terminal formatting to default.

## Functions Breakdown

| Function | Purpose & Behavior |
|---|---|
| `addCol(c, s)` | Wraps a string in an ANSI color code and appends `COL_RESET`. |
| `errMsg(m)` | Prints an error message prefixed with `[!]` in pastel peach. |
| `okMsg(m)` | Prints a confirmation message prefixed with `[+]` in pastel mint. |
| `makeProgressBar(done, total)` | Generates a 10-character ASCII progress bar using `#` and `.` alongside a percentage. |
| `askInt(q, lo, hi)` | Reads and validates an integer, checks its range, and re-prompts after invalid input. |
| `askLine(q)` | Displays a prompt in pastel blue and reads a complete line of text using `getline`. |

## Input Validation & Exception Safety

- **Prevents Stream Lockups:** Uses `getline` instead of raw `cin >> int`.
- **Strict Range & Type Checks:** Rejects non-numeric text, extra characters, and values outside the permitted range.
- **Exception-Driven Flow:** Uses standard exceptions such as `invalid_argument`, `out_of_range`, and `runtime_error` to handle invalid input safely.

## Integration with Other Modules

- **`member2_profile.hpp`:** Uses `askInt()`, `askLine()`, `addCol()`, `okMsg()`, and color constants for profile setup, item selection, quiz prompts, and file save confirmations.
- **`member3_careers.hpp`:** Uses `makeProgressBar()`, `askInt()`, `addCol()`, and color constants for career recommendations, skill gap percentages, career comparisons, and roadmap progress.
- **`main.cpp`:** Uses the module for the welcome banner, main menu, choice validation, and top-level error reporting.

---

**Module Developer:** Ehsan Ahmad  
**Module:** Member 1 - Console UI & Input Validation  
**Project:** RAAH - Career Planner
