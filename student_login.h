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
