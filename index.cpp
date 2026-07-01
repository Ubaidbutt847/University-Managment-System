#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <sstream>
#include <algorithm>
#include <regex>
using namespace std;

// ==================== VALIDATION FUNCTIONS ====================

bool isValidName(const string& name) {
    if (name.empty() || name.length() < 2 || name.length() > 50) return false;
    for (char c : name)
        if (!isalpha(c) && c != ' ' && c != '.') return false;
    return true;
}

bool isValidGender(const string& gender) {
    string g = gender;
    transform(g.begin(), g.end(), g.begin(), ::tolower);
    return (g == "male" || g == "female" || g == "m" || g == "f");
}

bool isValidAge(int age) {
    return (age >= 15 && age <= 100);
}

bool isValidID(int id) {
    return (id > 0 && id <= 999999);
}

bool isValidSemester(int semester) {
    return (semester >= 1 && semester <= 8);
}

bool isValidSession(int session) {
    return (session >= 2000 && session <= 2100);
}

bool isValidCreditHours(int hours) {
    return (hours >= 1 && hours <= 6);
}

bool isValidDepartment(const string& dept) {
    if (dept.empty() || dept.length() < 2 || dept.length() > 100) return false;
    for (char c : dept)
        if (!isalpha(c) && c != ' ' && c != '&' && c != '-') return false;
    return true;
}

bool isValidCourseName(const string& name) {
    return (!name.empty() && name.length() >= 2 && name.length() <= 100);
}

bool isValidGradeValue(float grade, float maxMarks) {
    return (grade >= 0.0f && grade <= maxMarks);
}

bool isDuplicateStudentID(const vector<class Student>& students, int id);
bool isDuplicateFacultyID(const vector<class Faculty>& faculties, int id);
bool isDuplicateCourseID(const vector<class Course>& courses, int id);

// ==================== INPUT HELPER FUNCTIONS ====================

int getValidInt(const string& prompt, int minVal, int maxVal) {
    int value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                cin.ignore(1000, '\n');
                return value;
            }
            cout << "  [!] Value must be between " << minVal 
                 << " and " << maxVal << ". Try again.\n";
        } else {
            cout << "  [!] Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

float getValidFloat(const string& prompt, float minVal, float maxVal) {
    float value;
    while (true) {
        cout << prompt;
        if (cin >> value) {
            if (value >= minVal && value <= maxVal) {
                return value;
            }
            cout << "  [!] Value must be between " << minVal 
                 << " and " << maxVal << ". Try again.\n";
        } else {
            cout << "  [!] Invalid input. Please enter a number.\n";
            cin.clear();
            cin.ignore(1000, '\n');
        }
    }
}

string getValidName(const string& prompt) {
    string name;
    while (true) {

        cout << prompt;
        getline(cin, name);
        // Trim leading/trailing spaces
        size_t start = name.find_first_not_of(' ');
        size_t end   = name.find_last_not_of(' ');
        if (start == string::npos) {
            cout << "  [!] Name cannot be empty.\n";
            continue;
        }
        name = name.substr(start, end - start + 1);
        if (isValidName(name)) return name;
        cout << "  [!] Invalid name. Use only letters and spaces "
             << "(2-50 characters).\n";
    }
}

string getValidGender(const string& prompt) {
    string gender;
    while (true) {
        cout << prompt;
        cin >> gender;
        cin.ignore(1000, '\n');
        if (isValidGender(gender)) {
            // Normalize
            string g = gender;
            transform(g.begin(), g.end(), g.begin(), ::tolower);
            if (g == "m") return "Male";
            if (g == "f") return "Female";
            if (g == "male") return "Male";
            return "Female";
        }
        cout << "  [!] Invalid gender. Enter Male/Female or M/F.\n";
    }
}

string getValidDepartment(const string& prompt) {
    string dept;
    while (true) {
        cout << prompt;
        getline(cin, dept);
        size_t start = dept.find_first_not_of(' ');
        size_t end   = dept.find_last_not_of(' ');
        if (start == string::npos) {
            cout << "  [!] Department cannot be empty.\n";
            continue;
        }
        dept = dept.substr(start, end - start + 1);
        if (isValidDepartment(dept)) return dept;
        cout << "  [!] Invalid department name (2-100 chars, "
             << "letters/spaces only).\n";
    }
}

string getValidCourseName(const string& prompt) {
    string name;
    while (true) {
        cout << prompt;
        getline(cin, name);
        size_t start = name.find_first_not_of(' ');
        size_t end   = name.find_last_not_of(' ');
        if (start == string::npos) {
            cout << "  [!] Course name cannot be empty.\n";
            continue;
        }
        name = name.substr(start, end - start + 1);
        if (isValidCourseName(name)) return name;
        cout << "  [!] Invalid course name (2-100 characters).\n";
    }
}

// ==================== CLASS DEFINITIONS ====================

class User {
protected:
    string name, department, gender;
    int id, age;
public:
    User() {}
    User(string Name, int ID, int Age, string Gender, string Department)
        : name(Name), id(ID), age(Age), gender(Gender), department(Department) {}

    virtual void display() {
        cout << endl;
        cout << "  Name            :   " << name       << endl;
        cout << "  ID              :   " << id         << endl;
        cout << "  Age             :   " << age        << endl;
        cout << "  Gender          :   " << gender     << endl;
        cout << "  Department      :   " << department << endl;
    }
};

class Student : public User {
private:
    vector<string>         Courses_Enrolled;
    vector<vector<float>>  Course_Grades;
    int semester, session;
public:
    Student(string Name, int ID, string Gender, int Age,
            int Session, int Semester, string Department)
        : semester(Semester), session(Session)
    {
        name = Name; id = ID; gender = Gender;
        age = Age; department = Department;
    }

    void setName      (string Name      ) { name       = Name;       }
    void setGender    (string Gender    ) { gender     = Gender;     }
    void setAge       (int    Age       ) { age        = Age;        }
    void setSession   (int    Session   ) { session    = Session;    }
    void setSemester  (int    Semester  ) { semester   = Semester;   }
    void setDepartment(string Department) { department = Department; }

    int    getID        () { return id;         }
    string getName      () { return name;       }
    string getGender    () { return gender;     }
    int    getAge       () { return age;        }
    string getDepartment() { return department; }
    int    getSession   () { return session;    }
    int    getSemester  () { return semester;   }

    bool isEnrolledIn(const string& courseName) {
        for (auto& c : Courses_Enrolled)
            if (c == courseName) return true;
        return false;
    }

    void setGradesForCourse(string courseName, vector<float> grades) {
        for (size_t i = 0; i < Courses_Enrolled.size(); ++i) {
            if (Courses_Enrolled[i] == courseName) {
                if (i < Course_Grades.size()) Course_Grades[i] = grades;
                else                          Course_Grades.push_back(grades);
                return;
            }
        }
    }

    vector<float> getCourseGrades(string courseName) {
        for (size_t i = 0; i < Courses_Enrolled.size(); ++i)
            if (Courses_Enrolled[i] == courseName && i < Course_Grades.size())
                return Course_Grades[i];
        return vector<float>(5, 0.0f);
    }

    void enrollCourse(string course) {
        Courses_Enrolled.push_back(course);
        Course_Grades.push_back(vector<float>{0.0f,0.0f,0.0f,0.0f,0.0f});
    }

    void display() override {
        User::display();
        cout << "  Session         :   " << session  << endl;
        cout << "  Semester        :   " << semester << endl;
        cout << "  Courses         :   ";
        if (Courses_Enrolled.empty()) { cout << "None"; }
        else {
            for (size_t i = 0; i < Courses_Enrolled.size(); ++i) {
                cout << Courses_Enrolled[i];
                if (i != Courses_Enrolled.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
};

class Faculty : public User {
    vector<string> assignedCourses;
public:
    Faculty(string Name, int ID, int Age, string Gender, string Department)
    {
        name = Name; id = ID; age = Age;
        gender = Gender; department = Department;
    }

    void setName      (string Name      ) { name       = Name;       }
    void setGender    (string Gender    ) { gender     = Gender;     }
    void setAge       (int    Age       ) { age        = Age;        }
    void setDepartment(string Department) { department = Department; }

    int    getID        () { return id;         }
    string getName      () { return name;       }
    string getGender    () { return gender;     }
    int    getAge       () { return age;        }
    string getDepartment() { return department; }

    bool isAssignedTo(const string& courseName) {
        for (auto& c : assignedCourses)
            if (c == courseName) return true;
        return false;
    }

    void assignedCourse(string course) {
        assignedCourses.push_back(course);
    }

    void display() override {
        User::display();
        cout << "  Courses         :   ";
        if (assignedCourses.empty()) { cout << "None"; }
        else {
            for (size_t i = 0; i < assignedCourses.size(); ++i) {
                cout << assignedCourses[i];
                if (i != assignedCourses.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
};

class Course {
    string department, courseName;
    int courseID, facultyID, creditHours;
    vector<int> studentIDs;
public:
    Course(string c_name, int c_id, int c_hours,
           int Faculty_ID, string c_department)
        : courseName(c_name), courseID(c_id), creditHours(c_hours),
          facultyID(Faculty_ID), department(c_department) {}

    void setName      (string c_name      ) { courseName  = c_name;       }
    void setHours     (int    c_hours     ) { creditHours = c_hours;      }
    void setFaculty   (int    Faculty_ID  ) { facultyID   = Faculty_ID;   }
    void setDepartment(string c_department) { department  = c_department; }

    int    getID        () { return courseID;   }
    int    getHours     () { return creditHours;}
    int    getFaculty   () { return facultyID;  }
    string getDepartment() { return department; }
    string getName      () { return courseName; }

    bool isStudentRegistered(int sid) {
        for (int id : studentIDs)
            if (id == sid) return true;
        return false;
    }

    void assignFaculty   (int fid) { facultyID = fid;              }
    void registerStudent (int sid) { studentIDs.push_back(sid);    }

    void display() {
        cout << "  Course ID       :   " << courseID   << endl;
        cout << "  Course Name     :   " << courseName << endl;
        cout << "  Credit Hours    :   " << creditHours<< endl;
        cout << "  Faculty ID      :   " << facultyID  << endl;
        cout << "  Department      :   " << department << endl;
        cout << "  Students        :   ";
        if (studentIDs.empty()) { cout << "None"; }
        else {
            for (size_t i = 0; i < studentIDs.size(); ++i) {
                cout << studentIDs[i];
                if (i != studentIDs.size() - 1) cout << ", ";
            }
        }
        cout << endl;
    }
};

// ==================== GLOBAL VECTORS ====================
vector<Student> students;
vector<Faculty> faculties;
vector<Course>  courses;

// ==================== DUPLICATE CHECK IMPLEMENTATIONS ====================

bool isDuplicateStudentID(int id) {
    for (auto& s : students)
        if (s.getID() == id) return true;
    return false;
}

bool isDuplicateFacultyID(int id) {
    for (auto& f : faculties)
        if (f.getID() == id) return true;
    return false;
}

bool isDuplicateCourseID(int id) {
    for (auto& c : courses)
        if (c.getID() == id) return true;
    return false;
}

// ==================== UTILITY ====================

void clearInput() {
    cin.clear();
    cin.ignore(10000, '\n');
}

void printDivider() {
    cout << string(50, '-') << endl;
}

// ==================== FILE I/O ====================

void save_student(const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        for (auto& s : students)
            file << s.getID()         << ","
                 << s.getName()       << ","
                 << s.getAge()        << ","
                 << s.getGender()     << ","
                 << s.getSession()    << ","
                 << s.getSemester()   << ","
                 << s.getDepartment() << "\n";
        file.close();
    } else cout << "  [!] Error: Unable to open students file.\n";
}

void save_faculty(const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        for (auto& f : faculties)
            file << f.getID()         << ","
                 << f.getName()       << ","
                 << f.getAge()        << ","
                 << f.getGender()     << ","
                 << f.getDepartment() << "\n";
        file.close();
    } else cout << "  [!] Error: Unable to open faculty file.\n";
}

void save_course(const string& filename) {
    ofstream file(filename);
    if (file.is_open()) {
        for (auto& c : courses)
            file << c.getID()         << ","
                 << c.getName()       << ","
                 << c.getHours()      << ","
                 << c.getFaculty()    << ","
                 << c.getDepartment() << "\n";
        file.close();
    } else cout << "  [!] Error: Unable to open courses file.\n";
}

void load_student(const string& filename) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        int lineNum = 0;
        while (getline(file, line)) {
            lineNum++;
            if (line.empty()) continue;
            stringstream ss(line);
            string idStr, name, ageStr, gender,
                   sessionStr, semesterStr, department;
            getline(ss, idStr,      ',');
            getline(ss, name,       ',');
            getline(ss, ageStr,     ',');
            getline(ss, gender,     ',');
            getline(ss, sessionStr, ',');
            getline(ss, semesterStr,',');
            getline(ss, department, ',');

            try {
                students.push_back(Student(
                    name, stoi(idStr), gender,
                    stoi(ageStr), stoi(sessionStr),
                    stoi(semesterStr), department
                ));
            } catch (...) {
                cout << "  [!] Skipping corrupted student record "
                     << "(line " << lineNum << ").\n";
            }
        }
        file.close();
    }
    // No error if file doesn't exist (first run)
}

void load_faculty(const string& filename) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        int lineNum = 0;
        while (getline(file, line)) {
            lineNum++;
            if (line.empty()) continue;
            stringstream ss(line);
            string idStr, name, ageStr, gender, department;
            getline(ss, idStr,     ',');
            getline(ss, name,      ',');
            getline(ss, ageStr,    ',');
            getline(ss, gender,    ',');
            getline(ss, department,',');

            try {
                faculties.push_back(Faculty(
                    name, stoi(idStr), stoi(ageStr),
                    gender, department
                ));
            } catch (...) {
                cout << "  [!] Skipping corrupted faculty record "
                     << "(line " << lineNum << ").\n";
            }
        }
        file.close();
    }
}

void load_course(const string& filename) {
    ifstream file(filename);
    if (file.is_open()) {
        string line;
        int lineNum = 0;
        while (getline(file, line)) {
            lineNum++;
            if (line.empty()) continue;
            stringstream ss(line);
            string idStr, name, hoursStr, facultyStr, department;
            getline(ss, idStr,     ',');
            getline(ss, name,      ',');
            getline(ss, hoursStr,  ',');
            getline(ss, facultyStr,',');
            getline(ss, department,',');

            try {
                courses.push_back(Course(
                    name, stoi(idStr), stoi(hoursStr),
                    stoi(facultyStr), department
                ));
            } catch (...) {
                cout << "  [!] Skipping corrupted course record "
                     << "(line " << lineNum << ").\n";
            }
        }
        file.close();
    }
}

// ==================== LOGIN ====================

bool login() {
    string username, password;
    int attempts = 0;
    const int MAX_ATTEMPTS = 3;

    while (attempts < MAX_ATTEMPTS) {
        system("cls");
        cout << "================================================" << endl;
        cout << "       University Management System             " << endl;
        cout << "================================================" << endl << endl;

        if (attempts > 0)
            cout << "  [!] Attempt " << attempts + 1
                 << " of " << MAX_ATTEMPTS << endl << endl;

        cout << "  Username : ";
        if (!(cin >> username) || username.empty()) {
            cout << "  [!] Invalid username format.\n";
            clearInput();
            system("pause");
            attempts++;
            continue;
        }

        cout << "  Password : ";
        if (!(cin >> password) || password.empty()) {
            cout << "  [!] Invalid password format.\n";
            clearInput();
            system("pause");
            attempts++;
            continue;
        }

        if (username == "admin" && password == "1234") {
            cout << endl << "  [✓] Login successful! Welcome, Admin." << endl;
            system("pause");
            return true;
        }

        cout << endl << "  [!] Invalid credentials. "
             << (MAX_ATTEMPTS - attempts - 1)
             << " attempt(s) remaining.\n";
        system("pause");
        attempts++;
    }

    cout << "\n  [!] Too many failed attempts. Exiting.\n";
    system("pause");
    return false;
}

// ==================== GRADE REPORT ====================

void generateReport() {
    system("cls");
    cout << "================================================" << endl;
    cout << "              Grade Report                      " << endl;
    cout << "================================================" << endl << endl;

    if (students.empty()) {
        cout << "  [!] No students in the system.\n";
        system("pause"); return;
    }
    if (courses.empty()) {
        cout << "  [!] No courses in the system.\n";
        system("pause"); return;
    }

    int studentID = getValidInt("  Enter Student ID : ", 1, 999999);
    int courseID  = getValidInt("  Enter Course ID  : ", 1, 999999);

    Student* studentPtr = nullptr;
    Course*  coursePtr  = nullptr;

    for (auto& s : students) if (s.getID() == studentID) { studentPtr = &s; break; }
    for (auto& c : courses)  if (c.getID() == courseID ) { coursePtr  = &c; break; }

    if (!studentPtr) { cout << "  [!] Student not found.\n"; system("pause"); return; }
    if (!coursePtr ) { cout << "  [!] Course not found.\n";  system("pause"); return; }

    // Check if student is enrolled
    if (!studentPtr->isEnrolledIn(coursePtr->getName())) {
        cout << "  [!] Student is not enrolled in this course.\n";
        system("pause"); return;
    }

    cout << endl;
    printDivider();
    cout << "  Student : " << studentPtr->getName()
         << "  (ID: " << studentID << ")" << endl;
    cout << "  Course  : " << coursePtr->getName()
         << "  (ID: " << courseID  << ")" << endl;
    printDivider();

    vector<float> grades = studentPtr->getCourseGrades(coursePtr->getName());

    if (grades.size() != 5) {
        cout << "  [!] Grade information not available.\n";
    } else {
        cout << "  Component       | Max  | Obtained" << endl;
        printDivider();
        cout << "  Finals          | 50   | " << grades[0] << endl;
        cout << "  Mids            | 25   | " << grades[1] << endl;
        cout << "  Quiz            | 5    | " << grades[2] << endl;
        cout << "  Assignment      | 5    | " << grades[3] << endl;
        cout << "  Project         | 15   | " << grades[4] << endl;
        printDivider();

        float total = grades[0]+grades[1]+grades[2]+grades[3]+grades[4];
        string Grade;
        if      (total >= 85) Grade = "A";
        else if (total >= 75) Grade = "B";
        else if (total >= 60) Grade = "C";
        else if (total >= 50) Grade = "D";
        else                  Grade = "F";

        cout << "  Total           | 100  | " << total << endl;
        printDivider();
        cout << "  Final Grade : " << Grade << endl;
    }
    system("pause");
}

// ==================== STUDENT MENU ====================

void studentMenu() {
    int choice;
    do {
        system("cls");
        cout << "================================================" << endl;
        cout << "            Student Management                  " << endl;
        cout << "================================================" << endl;
        cout << "  1. Add Student"       << endl;
        cout << "  2. Edit Student"      << endl;
        cout << "  3. View Student"      << endl;
        cout << "  4. Enroll in Course"  << endl;
        cout << "  5. Back"              << endl;
        printDivider();
        cout << "  Choice : ";
        cin >> choice;

        if (cin.fail()) {
            cout << "  [!] Invalid input.\n";
            clearInput(); system("pause"); continue;
        }

        switch (choice) {

        // -------- ADD STUDENT --------
        case 1: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Add New Student                   " << endl;
            cout << "================================================" << endl << endl;
            cin.ignore(1000, '\n');

            string name       = getValidName      ("  Name         : ");
            
            // ID with duplicate check
            int id;
            while (true) {
                id = getValidInt("  Student ID   : ", 1, 999999);
                if (isDuplicateStudentID(id)) {
                    cout << "  [!] Student ID " << id
                         << " already exists. Use a different ID.\n";
                } else break;
            }

            string gender     = getValidGender    ("  Gender (M/F) : ");
            int    age        = getValidInt        ("  Age          : ", 15, 100);
            int    session    = getValidInt        ("  Session Year : ", 2000, 2100);
            int    semester   = getValidInt        ("  Semester     : ", 1, 8);
            string department = getValidDepartment ("  Department   : ");

            students.push_back(
                Student(name, id, gender, age, session, semester, department)
            );
            save_student("students.txt");
            cout << "\n  [✓] Student added successfully.\n";
            system("pause");
            break;
        }

        // -------- EDIT STUDENT --------
        case 2: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Edit Student                      " << endl;
            cout << "================================================" << endl << endl;

            if (students.empty()) {
                cout << "  [!] No students in the system.\n";
                system("pause"); break;
            }

            int id = getValidInt("  Enter Student ID to edit : ", 1, 999999);
            bool found = false;

            for (auto& s : students) {
                if (s.getID() == id) {
                    found = true;
                    s.display();
                    cout << endl;
                    cout << "  1. Name\n  2. Gender\n  3. Age\n"
                         << "  4. Session\n  5. Semester\n  6. Department\n";
                    int attr = getValidInt("  Choice : ", 1, 6);
                    cin.ignore(1000, '\n');

                    switch (attr) {
                    case 1: {
                        string name = getValidName("  New Name         : ");
                        s.setName(name);
                        break;
                    }
                    case 2: {
                        string gender = getValidGender("  New Gender (M/F) : ");
                        s.setGender(gender);
                        break;
                    }
                    case 3: {
                        int age = getValidInt("  New Age          : ", 15, 100);
                        s.setAge(age);
                        break;
                    }
                    case 4: {
                        int session = getValidInt("  New Session Year : ", 2000, 2100);
                        s.setSession(session);
                        break;
                    }
                    case 5: {
                        int semester = getValidInt("  New Semester     : ", 1, 8);
                        s.setSemester(semester);
                        break;
                    }
                    case 6: {
                        string dept = getValidDepartment("  New Department   : ");
                        s.setDepartment(dept);
                        break;
                    }
                    }
                    save_student("students.txt");
                    cout << "\n  [✓] Student updated successfully.\n";
                    break;
                }
            }
            if (!found) cout << "  [!] Student not found.\n";
            system("pause");
            break;
        }

        // -------- VIEW STUDENT --------
        case 3: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Student Details                   " << endl;
            cout << "================================================" << endl << endl;

            if (students.empty()) {
                cout << "  [!] No students in the system.\n";
                system("pause"); break;
            }

            int id = getValidInt("  Enter Student ID : ", 1, 999999);
            bool found = false;
            for (auto& s : students) {
                if (s.getID() == id) {
                    s.display();
                    found = true;
                    break;
                }
            }
            if (!found) cout << "  [!] Student not found.\n";
            system("pause");
            break;
        }

        // -------- ENROLL IN COURSE --------
        case 4: {
            system("cls");
            cout << "================================================" << endl;
            cout << "           Enroll Student in Course             " << endl;
            cout << "================================================" << endl << endl;

            if (students.empty()) {
                cout << "  [!] No students in the system.\n";
                system("pause"); break;
            }
            if (courses.empty()) {
                cout << "  [!] No courses available.\n";
                system("pause"); break;
            }

            int studentID = getValidInt("  Enter Student ID : ", 1, 999999);
            int courseID  = getValidInt("  Enter Course ID  : ", 1, 999999);

            Student* sp = nullptr;
            Course*  cp = nullptr;
            for (auto& s : students) if (s.getID() == studentID) { sp = &s; break; }
            for (auto& c : courses)  if (c.getID() == courseID ) { cp = &c; break; }

            if (!sp) { cout << "  [!] Student not found.\n"; system("pause"); break; }
            if (!cp) { cout << "  [!] Course not found.\n";  system("pause"); break; }

            // Check already enrolled
            if (sp->isEnrolledIn(cp->getName())) {
                cout << "  [!] Student is already enrolled in '"
                     << cp->getName() << "'.\n";
                system("pause"); break;
            }

            // Check if student is already registered in course
            if (cp->isStudentRegistered(studentID)) {
                cout << "  [!] Student is already registered in this course.\n";
                system("pause"); break;
            }

            sp->enrollCourse(cp->getName());
            cp->registerStudent(studentID);
            save_student("students.txt");
            save_course("course.txt");
            cout << "\n  [✓] Enrollment successful.\n";
            system("pause");
            break;
        }

        case 5: return;
        default:
            cout << "  [!] Invalid option.\n";
            system("pause");
        }
    } while (true);
}

// ==================== FACULTY MENU ====================

void facultyMenu() {
    int choice;
    do {
        system("cls");
        cout << "================================================" << endl;
        cout << "            Faculty Management                  " << endl;
        cout << "================================================" << endl;
        cout << "  1. Add Faculty"       << endl;
        cout << "  2. Edit Faculty"      << endl;
        cout << "  3. View Faculty"      << endl;
        cout << "  4. Assign Course"     << endl;
        cout << "  5. Assign Grades"     << endl;
        cout << "  6. Back"              << endl;
        printDivider();
        cout << "  Choice : ";
        cin >> choice;

        if (cin.fail()) {
            cout << "  [!] Invalid input.\n";
            clearInput(); system("pause"); continue;
        }

        switch (choice) {

        // -------- ADD FACULTY --------
        case 1: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Add New Faculty                   " << endl;
            cout << "================================================" << endl << endl;
            cin.ignore(1000, '\n');

            string name = getValidName("  Name         : ");

            int id;
            while (true) {
                id = getValidInt("  Faculty ID   : ", 1, 999999);
                if (isDuplicateFacultyID(id)) {
                    cout << "  [!] Faculty ID " << id
                         << " already exists. Use a different ID.\n";
                } else break;
            }

            string gender     = getValidGender    ("  Gender (M/F) : ");
            int    age        = getValidInt        ("  Age          : ", 22, 100);
            string department = getValidDepartment ("  Department   : ");

            faculties.push_back(Faculty(name, id, age, gender, department));
            save_faculty("faculty.txt");
            cout << "\n  [✓] Faculty added successfully.\n";
            system("pause");
            break;
        }

        // -------- EDIT FACULTY --------
        case 2: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Edit Faculty                      " << endl;
            cout << "================================================" << endl << endl;

            if (faculties.empty()) {
                cout << "  [!] No faculty in the system.\n";
                system("pause"); break;
            }

            int id = getValidInt("  Enter Faculty ID to edit : ", 1, 999999);
            bool found = false;

            for (auto& f : faculties) {
                if (f.getID() == id) {
                    found = true;
                    f.display();
                    cout << endl;
                    cout << "  1. Name\n  2. Gender\n  3. Age\n  4. Department\n";
                    int attr = getValidInt("  Choice : ", 1, 4);
                    cin.ignore(1000, '\n');

                    switch (attr) {
                    case 1: { string name = getValidName     ("  New Name         : "); f.setName(name);   break; }
                    case 2: { string g    = getValidGender   ("  New Gender (M/F) : "); f.setGender(g);    break; }
                    case 3: { int age     = getValidInt       ("  New Age          : ", 22, 100); f.setAge(age); break; }
                    case 4: { string dept = getValidDepartment("  New Department   : "); f.setDepartment(dept); break; }
                    }
                    save_faculty("faculty.txt");
                    cout << "\n  [✓] Faculty updated successfully.\n";
                    break;
                }
            }
            if (!found) cout << "  [!] Faculty not found.\n";
            system("pause");
            break;
        }

        // -------- VIEW FACULTY --------
        case 3: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Faculty Details                   " << endl;
            cout << "================================================" << endl << endl;

            if (faculties.empty()) {
                cout << "  [!] No faculty in the system.\n";
                system("pause"); break;
            }

            int id = getValidInt("  Enter Faculty ID : ", 1, 999999);
            bool found = false;
            for (auto& f : faculties) {
                if (f.getID() == id) {
                    f.display();
                    found = true;
                    break;
                }
            }
            if (!found) cout << "  [!] Faculty not found.\n";
            system("pause");
            break;
        }

        // -------- ASSIGN COURSE TO FACULTY --------
        case 4: {
            system("cls");
            cout << "================================================" << endl;
            cout << "           Assign Course to Faculty             " << endl;
            cout << "================================================" << endl << endl;

            if (faculties.empty()) {
                cout << "  [!] No faculty in the system.\n";
                system("pause"); break;
            }
            if (courses.empty()) {
                cout << "  [!] No courses available.\n";
                system("pause"); break;
            }

            int facultyID = getValidInt("  Enter Faculty ID : ", 1, 999999);
            int courseID  = getValidInt("  Enter Course ID  : ", 1, 999999);

            Faculty* fp = nullptr;
            Course*  cp = nullptr;
            for (auto& f : faculties) if (f.getID() == facultyID) { fp = &f; break; }
            for (auto& c : courses)   if (c.getID() == courseID ) { cp = &c; break; }

            if (!fp) { cout << "  [!] Faculty not found.\n"; system("pause"); break; }
            if (!cp) { cout << "  [!] Course not found.\n";  system("pause"); break; }

            // Check already assigned
            if (fp->isAssignedTo(cp->getName())) {
                cout << "  [!] Faculty is already assigned to '"
                     << cp->getName() << "'.\n";
                system("pause"); break;
            }

            fp->assignedCourse(cp->getName());
            cp->assignFaculty(facultyID);
            save_faculty("faculty.txt");
            save_course("course.txt");
            cout << "\n  [✓] Course assigned successfully.\n";
            system("pause");
            break;
        }

        // -------- ASSIGN GRADES --------
        case 5: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Assign Grades                     " << endl;
            cout << "================================================" << endl << endl;

            if (faculties.empty()) {
                cout << "  [!] No faculty in the system.\n";
                system("pause"); break;
            }
            if (students.empty()) {
                cout << "  [!] No students in the system.\n";
                system("pause"); break;
            }
            if (courses.empty()) {
                cout << "  [!] No courses available.\n";
                system("pause"); break;
            }

            int facultyID = getValidInt("  Enter Faculty ID  : ", 1, 999999);
            int studentID = getValidInt("  Enter Student ID  : ", 1, 999999);
            int courseID  = getValidInt("  Enter Course ID   : ", 1, 999999);

            Faculty* fp = nullptr;
            Student* sp = nullptr;
            Course*  cp = nullptr;

            for (auto& f : faculties) if (f.getID() == facultyID) { fp = &f; break; }
            for (auto& s : students)  if (s.getID() == studentID) { sp = &s; break; }
            for (auto& c : courses)   if (c.getID() == courseID ) { cp = &c; break; }

            if (!fp) { cout << "  [!] Faculty not found.\n";  system("pause"); break; }
            if (!sp) { cout << "  [!] Student not found.\n";  system("pause"); break; }
            if (!cp) { cout << "  [!] Course not found.\n";   system("pause"); break; }

            // Validate faculty is assigned to this course
            if (cp->getFaculty() != facultyID) {
                cout << "  [!] Faculty ID " << facultyID
                     << " is not assigned to '" << cp->getName() << "'.\n";
                system("pause"); break;
            }

            // Validate student is enrolled in this course
            if (!sp->isEnrolledIn(cp->getName())) {
                cout << "  [!] Student '" << sp->getName()
                     << "' is not enrolled in '" << cp->getName() << "'.\n";
                system("pause"); break;
            }

            cout << "\n  Entering grades for " << sp->getName()
                 << " in " << cp->getName() << ":\n\n";

            vector<float> grades(5);
            grades[0] = getValidFloat("  Finals (0-50)      : ", 0, 50);
            grades[1] = getValidFloat("  Mids   (0-25)      : ", 0, 25);
            grades[2] = getValidFloat("  Quiz   (0-5)       : ", 0, 5);
            grades[3] = getValidFloat("  Assignment (0-5)   : ", 0, 5);
            grades[4] = getValidFloat("  Project   (0-15)   : ", 0, 15);

            sp->setGradesForCourse(cp->getName(), grades);
            save_student("students.txt");
            cout << "\n  [✓] Grades assigned successfully!\n";
            system("pause");
            break;
        }

        case 6: return;
        default:
            cout << "  [!] Invalid option.\n";
            system("pause");
        }
    } while (true);
}

// ==================== COURSE MENU ====================

void courseMenu() {
    int choice;
    do {
        system("cls");
        cout << "================================================" << endl;
        cout << "            Course Management                   " << endl;
        cout << "================================================" << endl;
        cout << "  1. Add Course"         << endl;
        cout << "  2. Edit Course"        << endl;
        cout << "  3. View Course"        << endl;
        cout << "  4. Assign Faculty"     << endl;
        cout << "  5. Register Student"   << endl;
        cout << "  6. Back"               << endl;
        printDivider();
        cout << "  Choice : ";
        cin >> choice;

        if (cin.fail()) {
            cout << "  [!] Invalid input.\n";
            clearInput(); system("pause"); continue;
        }

        switch (choice) {

        // -------- ADD COURSE --------
        case 1: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Add New Course                    " << endl;
            cout << "================================================" << endl << endl;
            cin.ignore(1000, '\n');

            string courseName = getValidCourseName("  Course Name   : ");

            int courseID;
            while (true) {
                courseID = getValidInt("  Course ID     : ", 1, 999999);
                if (isDuplicateCourseID(courseID)) {
                    cout << "  [!] Course ID " << courseID
                         << " already exists. Use a different ID.\n";
                } else break;
            }

            int creditHours = getValidInt("  Credit Hours  : ", 1, 6);

            // Optional: validate faculty ID exists
            int facultyID = getValidInt("  Faculty ID    : ", 0, 999999);
            if (facultyID != 0) {
                bool fExists = false;
                for (auto& f : faculties)
                    if (f.getID() == facultyID) { fExists = true; break; }
                if (!fExists)
                    cout << "  [!] Warning: Faculty ID " << facultyID
                         << " not found. Saved anyway.\n";
            }

            string department = getValidDepartment("  Department    : ");

            courses.push_back(
                Course(courseName, courseID, creditHours, facultyID, department)
            );
            save_course("course.txt");
            cout << "\n  [✓] Course added successfully.\n";
            system("pause");
            break;
        }

        // -------- EDIT COURSE --------
        case 2: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Edit Course                       " << endl;
            cout << "================================================" << endl << endl;

            if (courses.empty()) {
                cout << "  [!] No courses in the system.\n";
                system("pause"); break;
            }

            int id = getValidInt("  Enter Course ID to edit : ", 1, 999999);
            bool found = false;

            for (auto& c : courses) {
                if (c.getID() == id) {
                    found = true;
                    c.display();
                    cout << endl;
                    cout << "  1. Name\n  2. Credit Hours\n"
                         << "  3. Faculty\n  4. Department\n";
                    int attr = getValidInt("  Choice : ", 1, 4);
                    cin.ignore(1000, '\n');

                    switch (attr) {
                    case 1: {
                        string name = getValidCourseName("  New Course Name : ");
                        c.setName(name);
                        break;
                    }
                    case 2: {
                        int hours = getValidInt("  New Credit Hours : ", 1, 6);
                        c.setHours(hours);
                        break;
                    }
                    case 3: {
                        int fid = getValidInt("  New Faculty ID : ", 1, 999999);
                        bool fExists = false;
                        for (auto& f : faculties)
                            if (f.getID() == fid) { fExists = true; break; }
                        if (!fExists)
                            cout << "  [!] Warning: Faculty ID not found.\n";
                        c.setFaculty(fid);
                        break;
                    }
                    case 4: {
                        string dept = getValidDepartment("  New Department : ");
                        c.setDepartment(dept);
                        break;
                    }
                    }
                    save_course("course.txt");
                    cout << "\n  [✓] Course updated successfully.\n";
                    break;
                }
            }
            if (!found) cout << "  [!] Course not found.\n";
            system("pause");
            break;
        }

        // -------- VIEW COURSE --------
        case 3: {
            system("cls");
            cout << "================================================" << endl;
            cout << "              Course Details                    " << endl;
            cout << "================================================" << endl << endl;

            if (courses.empty()) {
                cout << "  [!] No courses in the system.\n";
                system("pause"); break;
            }

            int id = getValidInt("  Enter Course ID : ", 1, 999999);
            bool found = false;
            for (auto& c : courses) {
                if (c.getID() == id) {
                    c.display();
                    found = true;
                    break;
                }
            }
            if (!found) cout << "  [!] Course not found.\n";
            system("pause");
            break;
        }

        // -------- ASSIGN FACULTY --------
        case 4: {
            system("cls");
            cout << "================================================" << endl;
            cout << "           Assign Faculty to Course             " << endl;
            cout << "================================================" << endl << endl;

            if (faculties.empty()) {
                cout << "  [!] No faculty in the system.\n";
                system("pause"); break;
            }
            if (courses.empty()) {
                cout << "  [!] No courses in the system.\n";
                system("pause"); break;
            }

            int facultyID = getValidInt("  Enter Faculty ID : ", 1, 999999);
            int courseID  = getValidInt("  Enter Course ID  : ", 1, 999999);

            Faculty* fp = nullptr;
            Course*  cp = nullptr;
            for (auto& f : faculties) if (f.getID() == facultyID) { fp = &f; break; }
            for (auto& c : courses)   if (c.getID() == courseID ) { cp = &c; break; }

            if (!fp) { cout << "  [!] Faculty not found.\n"; system("pause"); break; }
            if (!cp) { cout << "  [!] Course not found.\n";  system("pause"); break; }

            if (fp->isAssignedTo(cp->getName())) {
                cout << "  [!] Faculty already assigned to '"
                     << cp->getName() << "'.\n";
                system("pause"); break;
            }

            fp->assignedCourse(cp->getName());
            cp->assignFaculty(facultyID);
            save_faculty("faculty.txt");
            save_course("course.txt");
            cout << "\n  [✓] Faculty assigned successfully.\n";
            system("pause");
            break;
        }

        // -------- REGISTER STUDENT --------
        case 5: {
            system("cls");
            cout << "================================================" << endl;
            cout << "         Register Student in Course             " << endl;
            cout << "================================================" << endl << endl;

            if (students.empty()) {
                cout << "  [!] No students in the system.\n";
                system("pause"); break;
            }
            if (courses.empty()) {
                cout << "  [!] No courses in the system.\n";
                system("pause"); break;
            }

            int studentID = getValidInt("  Enter Student ID : ", 1, 999999);
            int courseID  = getValidInt("  Enter Course ID  : ", 1, 999999);

            Student* sp = nullptr;
            Course*  cp = nullptr;
            for (auto& s : students) if (s.getID() == studentID) { sp = &s; break; }
            for (auto& c : courses)  if (c.getID() == courseID ) { cp = &c; break; }

            if (!sp) { cout << "  [!] Student not found.\n"; system("pause"); break; }
            if (!cp) { cout << "  [!] Course not found.\n";  system("pause"); break; }

            if (sp->isEnrolledIn(cp->getName())) {
                cout << "  [!] Student is already enrolled in '"
                     << cp->getName() << "'.\n";
                system("pause"); break;
            }

            if (cp->isStudentRegistered(studentID)) {
                cout << "  [!] Student is already registered in this course.\n";
                system("pause"); break;
            }

            sp->enrollCourse(cp->getName());
            cp->registerStudent(studentID);
            save_student("students.txt");
            save_course("course.txt");
            cout << "\n  [✓] Registration successful.\n";
            system("pause");
            break;
        }

        case 6: return;
        default:
            cout << "  [!] Invalid option.\n";
            system("pause");
        }
    } while (true);
}

// ==================== MAIN ====================

int main() {
    if (!login()) return 1;

    load_student("students.txt");
    load_faculty("faculty.txt");
    load_course("course.txt");

    int choice;
    do {
        system("cls");
        cout << "================================================" << endl;
        cout << "       University Management System             " << endl;
        cout << "================================================" << endl;
        cout << "  1. Student Management" << endl;
        cout << "  2. Faculty Management" << endl;
        cout << "  3. Course Management"  << endl;
        cout << "  4. Grade Report"       << endl;
        cout << "  5. Exit"               << endl;
        printDivider();
        cout << "  Choice : ";
        cin >> choice;

        if (cin.fail()) {
            cout << "  [!] Invalid input.\n";
            clearInput(); system("pause"); continue;
        }

        switch (choice) {
        case 1: studentMenu();    break;
        case 2: facultyMenu();    break;
        case 3: courseMenu();     break;
        case 4: generateReport(); break;
        case 5:
            cout << "\n  Goodbye!\n";
            return 0;
        default:
            cout << "  [!] Invalid choice.\n";
            system("pause");
        }
    } while (true);
}