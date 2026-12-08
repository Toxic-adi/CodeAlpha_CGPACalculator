# CGPA Calculator

A C++ console application for calculating CGPA, developed as Task 1 for the CodeAlpha internship.

## Features
- Calculates GPA per semester and overall CGPA.
- Supports a standard letter grade system with a 4.0 scale.
- Validates all user inputs, including grades, credit hours, and empty names.
- Displays a clean, tabular summary of all courses.

## Grading Scale
| Letter Grade | Points |
| :--- | :--- |
| A+ / A | 4.0 |
| A- | 3.7 |
| B+ | 3.3 |
| B | 3.0 |
| B- | 2.7 |
| C+ | 2.3 |
| C | 2.0 |
| C- | 1.7 |
| D | 1.0 |
| F | 0.0 |

## Build and Run
1. Ensure you have a C++ compiler installed (e.g., g++).
2. Open your terminal in the project directory.
3. Compile the program:
   `g++ -std=c++17 -Wall -Wextra -o cgpa.exe main.cpp`
4. Run the program:
   `./cgpa.exe`

## Sample Output
```
Enter the number of semesters: 1
Enter the number of courses for semester 1: 1
Enter course name: Programming
Enter letter grade (A+, A, A-, B+, B, B-, C+, C, C-, D, F): A
Enter credit hours (1-5): 3

Course Information:
+------------+------------------+--------+---------+---------------+
| Semester    | Course Name      | Grade | Credits | Grade Points   |
+------------+------------------+--------+---------+---------------+
|          1 |      Programming |      A |       3 |         12.00 |
+------------+------------------+--------+---------+---------------+

Semester GPAs:
Semester 1: 4.00

Overall CGPA: 4.00
```
