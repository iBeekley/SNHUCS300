
// Ivan Beekley
// SNHU CS300 Project Two
// 12.9.2026

#include <iostream>
#include <fstream>
#include <algorithm>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
#include <cctype>

using namespace std;

// Course structure
struct Course {
    string courseId;
    string courseTitle;
    vector<string> preRequisite;
};

// Removes extra whitespace from CSV fields
string trim(string text) {
    size_t start = text.find_first_not_of(" \t\r\n");

    if (start == string::npos) {
        return "";
    }

    size_t end = text.find_last_not_of(" \t\r\n");
    return text.substr(start, end - start + 1);
}

// Load courses from CSV file
void loadVector(const string& textFile, vector<Course>& courses) {
    ifstream file(textFile);

    if (file.is_open()) {
        courses.clear();

        string line;

        while (getline(file, line)) {
            stringstream ss(line);
            Course courseTemp;
            string preRequisite;

            if (!getline(ss, courseTemp.courseId, ',')) {
                continue;
            }

            if (!getline(ss, courseTemp.courseTitle, ',')) {
                continue;
            }

            courseTemp.courseId = trim(courseTemp.courseId);
            courseTemp.courseTitle = trim(courseTemp.courseTitle);

            while (getline(ss, preRequisite, ',')) {
                preRequisite = trim(preRequisite);

                if (!preRequisite.empty() && preRequisite != "-1") {
                    courseTemp.preRequisite.push_back(preRequisite);
                }
            }

            if (!courseTemp.courseId.empty()) {
                courses.push_back(courseTemp);
            }
        }

        file.close();

        cout << "All courses have been loaded." << endl;
    }
    else {
        cout << "File was not found." << endl;
    }
}

// Print all courses in alphanumeric order
void printCourses(vector<Course>& courses) {

    sort(courses.begin(), courses.end(),
        [](const Course& a, const Course& b) {
            return a.courseId < b.courseId;
        });

    for (const Course& course : courses) {
        cout << course.courseId << ", "
             << course.courseTitle << endl;
    }
}

// Find and print individual course information
void printCourseInfo(const vector<Course>& courses,
                     const string& courseNum) {

    bool found = false;

    for (const Course& course : courses) {

        if (course.courseId == courseNum) {
            found = true;

            cout << course.courseId << ", "
                 << course.courseTitle << endl;

            cout << "Prerequisites:" << endl;

            if (!course.preRequisite.empty()) {
                for (const string& preRequisite : course.preRequisite) {
                    cout << preRequisite << endl;
                }
            }
            else {
                cout << "No prerequisites exist." << endl;
            }

            break;
        }
    }

    if (!found) {
        cout << "Unable to find course." << endl;
    }
}

// Main program
int main() {

    vector<Course> courses;
    string textFile;
    string courseNum;

    int option = 0;

    cout << "Welcome to the course planner." << endl;

    while (option != 9) {

        cout << endl;
        cout << "1. Load data structure" << endl;
        cout << "2. Print courses" << endl;
        cout << "3. Print individual course" << endl;
        cout << "9. Exit" << endl;
        cout << "Make selection: ";

        if (!(cin >> option)) {
            cout << "Invalid selection." << endl;
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            continue;
        }

        switch (option) {

        case 1:
            loadVector("CS 300 ABCU_Advising_Program_Input.csv", courses);
            break;

        case 2:
            if (courses.empty()) {
                cout << "Please load the courses first." << endl;
            }
            else {
                cout << "Here are the courses:" << endl;
                printCourses(courses);
            }
            break;

        case 3:
            if (courses.empty()) {
                cout << "Please load the courses first." << endl;
            }
            else {
                cout << "Enter course number: ";
                cin >> courseNum;

                printCourseInfo(courses, courseNum);
            }
            break;

        case 9:
            cout << "Goodbye." << endl;
            break;

        default:
            cout << option << " is not a valid choice." << endl;
            break;
        }
    }

    return 0;
}
