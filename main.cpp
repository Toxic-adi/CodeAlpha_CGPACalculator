#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include <limits>

using namespace std;

// Structure to hold course information
struct Course {
    string name;
    string grade;
    int credits;
    double gradePoints;
    int semester;
};

// Function to convert letter grade to grade points
double gradeToPoints(const string& grade) {
    if (grade == "A+") return 4.0;
    else if (grade == "A") return 4.0;
    else if (grade == "A-") return 3.7;
    else if (grade == "B+") return 3.3;
    else if (grade == "B") return 3.0;
    else if (grade == "B-") return 2.7;
    else if (grade == "C+") return 2.3;
    else if (grade == "C") return 2.0;
    else if (grade == "C-") return 1.7;
    else if (grade == "D") return 1.0;
    else if (grade == "F") return 0.0;
    else return 0.0; // Invalid grade
}

// Function to validate input
bool validateInput(int value, int min, int max) {
    return (value >= min) && (value <= max);
}

// Function to get valid integer input
int getValidIntInput(const string& prompt, int min, int max) {
    int value;
    while (true) {
        cout << prompt;
        cin >> value;

        if (cin.fail() || !validateInput(value, min, max)) {
            cin.clear(); // Clear error flag
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Discard bad input
            cout << "Invalid input. Please enter a number between " << min << " and " << max << ".\n";
        } else {
            cin.ignore(numeric_limits<streamsize>::max(), '\n'); // Clear input buffer
            return value;
        }
    }
}

// Function to get valid string input
string getValidStringInput(const string& prompt) {
    string input;
    while (true) {
        cout << prompt;
        getline(cin, input);

        if (input.empty()) {
            cout << "Course name cannot be empty. Please try again.\n";
        } else {
            return input;
        }
    }
}

// Function to get valid grade input
string getValidGradeInput(const string& prompt) {
    string grade;
    const vector<string> validGrades = {"A+", "A", "A-", "B+", "B", "B-", "C+", "C", "C-", "D", "F"};

    while (true) {
        cout << prompt;
        getline(cin, grade);

        // Convert to uppercase for case-insensitive comparison
        for (char &c : grade) {
            c = toupper(c);
        }

        bool isValid = false;
        for (const string& validGrade : validGrades) {
            if (grade == validGrade) {
                isValid = true;
                break;
            }
        }

        if (!isValid) {
            cout << "Invalid grade. Please enter one of: A+, A, A-, B+, B, B-, C+, C, C-, D, F\n";
        } else {
            return grade;
        }
    }
}

// Function to calculate GPA for a semester
double calculateSemesterGPA(const vector<Course>& courses) {
    double totalGradePoints = 0.0;
    int totalCredits = 0;

    for (const Course& course : courses) {
        totalGradePoints += course.gradePoints * course.credits;
        totalCredits += course.credits;
    }

    if (totalCredits == 0) return 0.0; // Avoid division by zero
    return totalGradePoints / totalCredits;
}

// Function to display course information in a table
void displayCourseTable(const vector<Course>& allCourses) {
    cout << "\nCourse Information:\n";
    cout << "+------------+------------------+--------+---------+---------------+\n";
    cout << "| Semester    | Course Name      | Grade | Credits | Grade Points   |\n";
    cout << "+------------+------------------+--------+---------+---------------+\n";

    for (const Course& course : allCourses) {
        cout << "| " << setw(10) << course.semester
            << " | " << setw(16) << course.name
            << " | " << setw(6) << course.grade
            << " | " << setw(7) << course.credits
            << " | " << setw(13) << fixed << setprecision(2) << course.gradePoints * course.credits
            << " |\n";
    }

    cout << "+------------+------------------+--------+---------+---------------+\n\n";
}

// Function to display semester GPAs and overall CGPA
void displayGPAs(const vector<double>& semesterGPAs, double cgpa) {
    cout << "Semester GPAs:\n";
    for (size_t i = 0; i < semesterGPAs.size(); ++i) {
        cout << "Semester " << i + 1 << ": " << fixed << setprecision(2) << semesterGPAs[i] << "\n";
    }
    cout << "\nOverall CGPA: " << fixed << setprecision(2) << cgpa << "\n\n";
}

int main() {
    vector<Course> allCourses;
    vector<double> semesterGPAs;

    // Get number of semesters
    int numSemesters = getValidIntInput("Enter the number of semesters: ", 1, 10);

    for (int semester = 1; semester <= numSemesters; ++semester) {
        vector<Course> semesterCourses;

        // Get number of courses for this semester
        int numCourses = getValidIntInput("Enter the number of courses for semester " + to_string(semester) + ": ", 1, 10);

        for (int i = 0; i < numCourses; ++i) {
            Course course;

            // Get course information
            course.name = getValidStringInput("Enter course name: ");
            course.grade = getValidGradeInput("Enter letter grade (A+, A, A-, B+, B, B-, C+, C, C-, D, F): ");
            course.credits = getValidIntInput("Enter credit hours (1-5): ", 1, 5);
            course.semester = semester;
            course.gradePoints = gradeToPoints(course.grade);

            semesterCourses.push_back(course);
            allCourses.push_back(course);
        }

        // Calculate and store semester GPA
        double semesterGPA = calculateSemesterGPA(semesterCourses);
        semesterGPAs.push_back(semesterGPA);
    }

    // Calculate overall CGPA
    double totalGradePoints = 0.0;
    int totalCredits = 0;

    for (const Course& course : allCourses) {
        totalGradePoints += course.gradePoints * course.credits;
        totalCredits += course.credits;
    }

    double cgpa = (totalCredits > 0) ? (totalGradePoints / totalCredits) : 0.0;

    // Display results
    displayCourseTable(allCourses);
    displayGPAs(semesterGPAs, cgpa);

    return 0;
}