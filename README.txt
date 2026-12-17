CHADA TECH CLOCK - CS 210 PROJECT ONE
Author: Kevine Lumingu

FILES
- ChadaTechClock.cpp: Complete C++ source code for the clock program.

BUILDING
This project uses standard C++ and does not require external libraries.

Visual Studio:
1. Create a new Console App (C++) project.
2. Add ChadaTechClock.cpp to the project (or replace the generated source file).
3. Build and run the project.

Command line (with a C++17 compiler):
    g++ -std=c++17 -Wall -Wextra -pedantic ChadaTechClock.cpp -o ChadaTechClock

PROGRAM BEHAVIOR
- Prompts separately for the starting hour (0-23), minute (0-59), and second (0-59).
- Displays 12-hour and 24-hour clocks simultaneously.
- Menu options add one hour, minute, or second to the shared time, or exit.
- Handles rollover at 60 seconds, 60 minutes, and 24 hours.

AI USE DISCLOSURE
AI assistance was used to help develop and test the source code. Review the course's
AI usage and citation instructions and make any disclosure required by your instructor
before submitting.
