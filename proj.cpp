#include <iostream>
#include <string>
#include <sstream> // for stringstream
using namespace std;

int main() {
    int ch;
    string courses[5] = {"phy101", "math101", "isl101", "eng101", "cs101"};
    string courseNames[5] = {
        "PHY101 - Physics",
        "MATH101 - Calculus",
        "ISL101 - Islamic Studies",
        "ENG101 - Functional English",
        "CS101 - Introduction to Computing"
    };

    string name;
    string roll;
    string enrolledCourses[5];
    int courseCount = 0;
    int studentID = 1; // for auto-generated roll numbers

    while (true) {
        cout << "\n\n===== Course Registration Portal =====\n";
        cout << "1. Enroll in Courses\n";
        cout << "2. Update Course Enrollment\n";
        cout << "3. Withdraw from Courses\n";
        cout << "0. Exit\n";
        cout << "Enter your choice: ";
        cin >> ch;
        cin.ignore();

        if (ch == 0) {
            cout << "Exiting the program. Goodbye!\n";
            break;
        }

        switch (ch) {
            case 1: {
                if (courseCount >= 5) {
                    cout << "You have already enrolled in 5 courses.\n";
                    break;
                }

                cout << "Enter your name: ";
                getline(cin, name);

                // Auto-generate roll number
                stringstream ss;
                ss << "UCP" << (100 + studentID);
                roll = ss.str();
                studentID++;

                cout << "\nAvailable Courses:\n";
                for (int i = 0; i < 5; i++) {
                    cout << "- " << courses[i] << " (" << courseNames[i] << ")\n";
                }

                int choice;
                cout << "How many courses you want to enroll in (max 5): ";
                cin >> choice;
                cin.ignore();

                if (choice < 1 || choice > 5) {
                    cout << "Invalid number of courses. Try again.\n";
                    break;
                }

                for (int i = 0; i < choice; i++) {
                    string code;
                    bool valid = false;

                    cout << "Enter course code " << (i + 1) << ": ";
                    getline(cin, code);

                    for (int j = 0; j < 5; j++) {
                        if (code == courses[j]) {
                            enrolledCourses[courseCount++] = code;
                            valid = true;
                            break;
                        }
                    }

                    if (!valid) {
                        cout << "Invalid course code. Try again.\n";
                        i--; // repeat this input
                    }
                }

                cout << "\n" << name << " (Roll No: " << roll << ") is enrolled in:\n";
                for (int i = 0; i < courseCount; i++) {
                    cout << "- " << enrolledCourses[i] << endl;
                }
                break;
            }

            case 2: {
                if (courseCount == 0) {
                    cout << "No courses to update. Please enroll first.\n";
                    break;
                }

                cout << "Enter the course code you want to update: ";
                string oldCode, newCode;
                getline(cin, oldCode);

                bool found = false;
                for (int i = 0; i < courseCount; i++) {
                    if (enrolledCourses[i] == oldCode) {
                        cout << "Enter new course code: ";
                        getline(cin, newCode);

                        bool valid = false;
                        for (int j = 0; j < 5; j++) {
                            if (newCode == courses[j]) {
                                enrolledCourses[i] = newCode;
                                valid = true;
                                break;
                            }
                        }

                        if (!valid) {
                            cout << "Invalid new course code.\n";
                        } else {
                            cout << "Course updated successfully.\n";
                        }

                        found = true;
                        break;
                    }
                }

                if (!found) {
                    cout << "Course code not found in enrolled list.\n";
                }

                break;
            }

            case 3: {
                if (courseCount == 0) {
                    cout << "No courses to withdraw from.\n";
                    break;
                }

                cout << "Enter the course code to withdraw: ";
                string withdrawCode;
                getline(cin, withdrawCode);

                bool found = false;
                for (int i = 0; i < courseCount; i++) {
                    if (enrolledCourses[i] == withdrawCode) {
                        for (int j = i; j < courseCount - 1; j++) {
                            enrolledCourses[j] = enrolledCourses[j + 1];
                        }
                        courseCount--;
                        cout << "Course withdrawn successfully.\n";
                        found = true;
                        break;
                    }
                }

                if (!found) {
                    cout << "Course not found in enrolled list.\n";
                }

                break;
            }

            default:
                cout << "Invalid choice. Try again.\n";
        }
    }

    return 0;
}




		


