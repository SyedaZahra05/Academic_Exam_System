#ifndef STUDENT_H
#define STUDENT_H

#include "../common.h"

bool studentExists(const string& id, StudentAccount* out = 0);
void registerStudent();
bool loginStudent(StudentAccount& s);
void setStudentPassword(const string& id, const string& pw);
void changeStudentPassword(StudentAccount& s);
void forgotStudentPassword();
vector<ExamNotice> studentExams(const StudentAccount& s);
void checkSyllabus(const StudentAccount& s);
void studentDashboard(StudentAccount& s);
void studentPortal();

#endif // STUDENT_H
#include "student.h"

bool loginStudent(StudentAccount& s) {
    banner("STUDENT LOGIN");
    while (true) {
        string id = readLine("  Student ID (0 to go back): ");
        if (id == "0") return false;
        string pw = readLine("  Password: ");
        if (studentExists(id, &s) && pw == s.password) {
            cout << "\n  [OK] Welcome, " << s.name << "!\n";
            return true;
        }
        cout << "  [!] Invalid ID or password. Enter again.\n";
    }
}
#include "student.h"

void setStudentPassword(const string& id, const string& pw) {
    vector<StudentAccount> v = loadStudents();
    for (size_t i = 0; i < v.size(); i++)
        if (id == v[i].studentID) copyStr(v[i].password, sizeof(v[i].password), pw);
    saveStudents(v);
}

void changeStudentPassword(StudentAccount& s) {
    banner("CHANGE PASSWORD");
    while (true) {
        string old = readLine("  Current password (0 to cancel): ");
        if (old == "0") return;
        if (old == s.password) break;
        cout << "  [!] Wrong password. Enter again.\n";
    }
    string np = readNewPassword("New password");
    setStudentPassword(s.studentID, np);
    copyStr(s.password, sizeof(s.password), np);
    cout << "\n  [OK] Password changed.\n";
}

// Student proves who they are with ID + full name + department + batch
void forgotStudentPassword() {
    banner("FORGOT PASSWORD (STUDENT)");
    while (true) {
        string id = readLine("  Your Student ID (0 to cancel): ");
        if (id == "0") return;
        StudentAccount s;
        if (!studentExists(id, &s)) { cout << "  [!] No student with that ID. Enter again.\n"; continue; }
        while (true) {
            string name = readLine("  Your full name as registered (0 to cancel): ");
            if (name == "0") return;
            string dept = readNonEmpty("  Your department: ");
            int batch = readPositiveInt("  Your batch: ");
            if (upper(name) == upper(s.name) && upper(dept) == upper(s.dept) && batch == s.batch) {
                setStudentPassword(id, readNewPassword("New password"));
                cout << "\n  [OK] Password reset. You can log in with the new password.\n";
                return;
            }
            cout << "  [!] Those details do not match this account. Enter again.\n";
        }
    }
}
#include "student.h"

// ---------------------- Student operations -------------------
bool studentExists(const string& id, StudentAccount* out /* = 0 */) {
    vector<StudentAccount> v = loadStudents();
    for (size_t i = 0; i < v.size(); i++)
        if (id == v[i].studentID) { if (out) *out = v[i]; return true; }
    return false;
}

void registerStudent() {
    banner("REGISTER STUDENT");
    StudentAccount s; memset(&s, 0, sizeof(s));
    string id;
    while (true) {
        id = readId("  Student ID (0 to cancel): ");
        if (id == "0") return;
        if (!studentExists(id)) break;
        cout << "  [!] Student ID already exists. Enter a different ID.\n";
    }
    copyStr(s.studentID, sizeof(s.studentID), id);
    copyStr(s.password, sizeof(s.password), readNewPassword("Password"));
    copyStr(s.name, sizeof(s.name), readNonEmpty("  Full name: "));
    copyStr(s.dept, sizeof(s.dept), upper(readNonEmpty("  Department: ")));
    s.batch = readPositiveInt("  Batch: ");
    s.section = readSection("  Section: ");
    ofstream out(STUDENT_FILE, ios::binary | ios::app);
    out.write((char*)&s, sizeof(s));
    cout << "\n  [OK] Student registered successfully. You can log in now.\n";
}
