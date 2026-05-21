#include <iostream>
#include <fstream>
#include <iomanip>
#include <string>
#include <cctype>
using namespace std;

const int MAX_COURSES = 10;
const int MAX_STUDENTS = 100;

struct Student {
    string id;
    string name;
    string nationalID;
    int numCourses;
    string courses[MAX_COURSES];
    float grades[MAX_COURSES];
    int creditHours[MAX_COURSES];
    float gpa;
    string studyPlan;
};

Student students[MAX_STUDENTS];
int studentCount = 0;

bool isNumeric(const string& str) {
    for (char ch : str) {
        if (!isdigit(ch)) return false;
    }
    return true;
}

bool isAlphaOnly(const string& str) {
    for (char ch : str) {
        if (!isalpha(ch) && !isspace(ch)) return false;
    }
    return true;
}

bool isAlphanumeric(const string& str) {
    for (char ch : str) {
        if (!isalnum(ch)) return false;
    }
    return true;
}

void drawBorder() {
    cout << "\n" << string(70, '-') << "\n";
}

void drawHeader(const string& title) {
    drawBorder();
    cout << setw(35 + title.length() / 2) << title << endl;
    drawBorder();
}

float calculateGPA(const float grades[], const int creditHours[], int count) {
    float totalGradePoints = 0;
    int totalCredits = 0;
    for (int i = 0; i < count; ++i) {
        totalGradePoints += grades[i] * creditHours[i];
        totalCredits += creditHours[i];
    }
    return totalCredits == 0 ? 0 : totalGradePoints / totalCredits;
}

void saveToFile() {
    ofstream out("students.txt");
    for (int k = 0; k < studentCount; ++k) {
        Student& s = students[k];
        out << "ID: " << s.id << "\n";
        out << "Name: " << s.name << "\n";
        out << "National ID: " << s.nationalID << "\n";
        out << "Courses:\n";
        for (int i = 0; i < s.numCourses; ++i) {
            out << "  - " << s.courses[i] << ": " << s.grades[i] << " (Credit Hours: " << s.creditHours[i] << ")\n";
        }
        out << "GPA: " << fixed << setprecision(2) << s.gpa << "\n";
        out << "Study Plan: " << s.studyPlan << "\n";
        out << "---\n";
    }
    out.close();
}

void loadFromFile() {
    ifstream in("students.txt");
    studentCount = 0;
    string line;
    while (getline(in, line)) {
        if (line.empty()) continue;
        Student s;
        s.id = line.substr(line.find(":") + 2);
        getline(in, line); s.name = line.substr(line.find(":") + 2);
        getline(in, line); s.nationalID = line.substr(line.find(":") + 2);
        getline(in, line);
        int courseIndex = 0;
        while (getline(in, line)) {
            if (line.find("  - ") != 0) break;
            size_t colon = line.find(":");
            size_t creditPos = line.find("Credit Hours:");
            s.courses[courseIndex] = line.substr(4, colon - 4);
            s.grades[courseIndex] = stof(line.substr(colon + 2, creditPos - colon - 2));
            s.creditHours[courseIndex] = stoi(line.substr(creditPos + 13));
            courseIndex++;
        }
        s.numCourses = courseIndex;
        s.gpa = stof(line.substr(line.find(":") + 2));
        getline(in, line); s.studyPlan = line.substr(line.find(":") + 2);
        getline(in, line);
        students[studentCount++] = s;
    }
    in.close();
}

void addStudent() {
    drawHeader("Add Student");
    Student s;

    do {
        cout << "Enter ID (alphanumeric): ";
        cin >> ws;
        getline(cin, s.id);
    } while (!isAlphanumeric(s.id));

    for (int i = 0; i < studentCount; ++i) {
        if (students[i].id == s.id) {
            cout << "ID already exists.\n";
            return;
        }
    }

    do {
        cout << "Enter name (letters only): ";
        cin >> ws;
        getline(cin, s.name);
    } while (!isAlphaOnly(s.name));

    bool valid = false;
    while (!valid) {
        cout << "Enter National ID (14 digits): ";
        cin >> s.nationalID;
        if (s.nationalID.length() != 14 || !isNumeric(s.nationalID)) {
            cout << "Invalid National ID. Must be 14 digits.\n";
            continue;
        }
        bool exists = false;
        for (int i = 0; i < studentCount; ++i) {
            if (students[i].nationalID == s.nationalID) {
                exists = true;
                break;
            }
        }
        if (exists) {
            cout << "This National ID already exists.\n";
        }
        else {
            valid = true;
        }
    }

    cout << "Enter number of courses: ";
    while (!(cin >> s.numCourses) || s.numCourses <= 0 || s.numCourses > MAX_COURSES) {
        cout << "Invalid input. Enter a number between 1 and " << MAX_COURSES << ": ";
        cin.clear(); cin.ignore(10000, '\n');
    }

    for (int i = 0; i < s.numCourses; ++i) {
        cout << "  Course " << i + 1 << " name: ";
        cin >> ws;
        getline(cin, s.courses[i]);

        cout << "  Grade (0.00 - 4.00): ";
        while (!(cin >> s.grades[i]) || s.grades[i] < 0.0 || s.grades[i] > 4.0) {
            cout << "Invalid grade. Enter value between 0.00 and 4.00: ";
            cin.clear(); cin.ignore(10000, '\n');
        }

        cout << "  Credit Hours: ";
        while (!(cin >> s.creditHours[i]) || s.creditHours[i] <= 0) {
            cout << "Invalid credit hours. Enter a positive number: ";
            cin.clear(); cin.ignore(10000, '\n');
        }
    }

    cout << "Enter study plan: ";
    cin >> ws;
    getline(cin, s.studyPlan);

    s.gpa = calculateGPA(s.grades, s.creditHours, s.numCourses);
    students[studentCount++] = s;
    saveToFile();
    cout << "\nStudent added successfully.\n";
}

void updateStudent() {
    drawHeader("Update Student");
    string id;
    cout << "Enter student ID to update: ";
    cin >> ws;
    getline(cin, id);
    for (int i = 0; i < studentCount; ++i) {
        Student& s = students[i];
        if (students[i].id == id) {
            cout << "Enter new name: ";
            cin >> ws;
            getline(cin, s.name);
            cout << "Enter new National ID: ";
            cin >> s.nationalID;
            while (s.nationalID.length() != 14) {
                cout << "Incorrect National ID. Please enter exactly 14 digits: ";
                cin >> s.nationalID;
            }
            cout << "Enter number of courses: ";
            cin >> s.numCourses;
            if (s.numCourses > MAX_COURSES) s.numCourses = MAX_COURSES;
            for (int j = 0; j < s.numCourses; ++j) {
                cout << "  Course " << j + 1 << " name: ";
                cin >> ws;
                getline(cin, s.courses[j]);
                cout << "  Grade: ";
                cin >> s.grades[j];
                while (s.grades[j] < 0.00 || s.grades[j] > 4.00) {
                    cout << "Incorrect Grade. Please enter Grade Between 0.00 and 4.00: ";
                    cin >> s.grades[j];
                }
                cout << "  Credit Hours for this course: ";
                cin >> s.creditHours[j];
                while (s.creditHours[j] <= 0) {
                    cout << "Invalid Credit Hours. Please enter a positive number: ";
                    cin >> s.creditHours[j];
                }
            }
            s.gpa = calculateGPA(s.grades, s.creditHours, s.numCourses);
            saveToFile();
            cout << "Student updated.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

void displayStudents() {
    drawHeader("All Students");
    int choice;
    cout << "How would you like to sort the students?\n";
    cout << "1. By ID\n2. By Name\n3. By GPA\nEnter your choice: ";
    cin >> choice;
    switch (choice) {
    case 1:
        for (int i = 0; i < studentCount - 1; ++i)
            for (int j = i + 1; j < studentCount; ++j)
                if (students[i].id > students[j].id) swap(students[i], students[j]);
        break;
    case 2:
        for (int i = 0; i < studentCount - 1; ++i)
            for (int j = i + 1; j < studentCount; ++j)
                if (students[i].name > students[j].name) swap(students[i], students[j]);
        break;
    case 3:
        for (int i = 0; i < studentCount - 1; ++i)
            for (int j = i + 1; j < studentCount; ++j)
                if (students[i].gpa < students[j].gpa) swap(students[i], students[j]);
        break;
    default:
        cout << "Invalid choice. Displaying students unsorted.\n";
        break;
    }
    cout << left << setw(10) << "ID" << setw(25) << "Name" << setw(15) << "NationalID" << setw(8) << "GPA" << endl;
    drawBorder();
    for (int i = 0; i < studentCount; ++i) {
        Student& s = students[i];
        cout << left << setw(10) << s.id << setw(25) << s.name << setw(15) << s.nationalID << setw(8) << fixed << setprecision(2) << s.gpa << endl;
    }
    drawBorder();
}

void searchStudent() {
    drawHeader("Search Student");
    string id;
    cout << "Enter student ID to search: ";
    cin >> ws;
    getline(cin, id);
    for (int i = 0; i < studentCount; ++i) {
        Student& s = students[i];
        if (students[i].id == id) {
            cout << "Name: " << s.name << "\nNational ID: " << s.nationalID << "\nCourses:\n";
            for (int j = 0; j < s.numCourses; ++j)
                cout << "  - " << s.courses[j] << ": " << s.grades[j] << " (Credits: " << s.creditHours[j] << ")" << endl;
            cout << "GPA: " << s.gpa << endl;
            cout << "Study Plan: " << s.studyPlan << endl;
            return;
        }
    }
    cout << "Student not found.\n";
}

void deleteStudent() {
    drawHeader("Delete Student");
    string id;
    cout << "Enter student ID to delete: ";
    cin >> ws;
    getline(cin, id);
    for (int i = 0; i < studentCount; ++i) {
        if (students[i].id == id) {
            for (int j = i; j < studentCount - 1; ++j)
                students[j] = students[j + 1];
            --studentCount;
            saveToFile();
            cout << "Student deleted.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

void UpdateStudyPlan() {
    drawHeader("Add Study Plan");
    string id;
    cout << "Enter student ID to add a study plan: ";
    cin >> ws;
    getline(cin, id);
    for (int i = 0; i < studentCount; ++i) {
        Student& s = students[i];
        if (students[i].id == id) {
            cout << "Enter new study plan: ";
            cin >> ws;
            getline(cin, s.studyPlan);
            saveToFile();
            cout << "Study plan added successfully.\n";
            return;
        }
    }
    cout << "Student not found.\n";
}

void showStudyPlan() {
    drawHeader("Study Plans");
    for (int i = 0; i < studentCount; ++i) {
        Student& s = students[i];
        cout << "ID: " << s.id << " | Name: " << s.name << endl;
        cout << "Study Plan: " << s.studyPlan << "\n\n";
    }
    drawBorder();
}

void menu() {
    int choice;
    do {
        drawHeader("Main Menu");
        cout << "1. Add Student\n";
        cout << "2. Display All Students\n";
        cout << "3. Search Student\n";
        cout << "4. Delete Student\n";
        cout << "5. Update Student\n";
        cout << "6. Add Study Plan\n";
        cout << "7. Show Study Plans\n";
        cout << "8. Exit\n";
        cout << "\nEnter your choice: ";
        cin >> choice;
        switch (choice) {
        case 1: addStudent(); break;
        case 2: displayStudents(); break;
        case 3: searchStudent(); break;
        case 4: deleteStudent(); break;
        case 5: updateStudent(); break;
        case 6: UpdateStudyPlan(); break;
        case 7: showStudyPlan(); break;
        case 8:
            saveToFile();
            cout << "Exiting...\n";
            return;
        default: cout << "Invalid choice, try again.\n"; break;
        }
    } while (true);
}

int main() {
    loadFromFile();
    menu();
    return 0;
}