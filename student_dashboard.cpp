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
#include "../Exam/exam.h"
#include "../Result/result.h"

void studentDashboard(StudentAccount& s) {
    while (true) {
        banner("STUDENT DASHBOARD");
        cout << "  Student : " << s.name << " (" << s.studentID << ")\n"
             << "  Batch   : " << s.dept << " | Batch " << s.batch << " | Section " << s.section << "\n"
             << "  Today   : " << todayDate() << "\n";
        displayRoutine(true, s.dept, s.batch, s.section, "");
        menuBox("STUDENT MENU", {"1. Refresh routine", "2. See syllabus", "3. Exam history & results",
                                 "4. Change password", "5. Logout"});
        int c = readInt("  Choice: ");
        if (c == 1) continue;
        else if (c == 2) checkSyllabus(s);
        else if (c == 3) { banner("EXAM HISTORY & RESULTS"); showHistory(studentExams(s), "", true); }
        else if (c == 4) changeStudentPassword(s);
        else if (c == 5) { cout << "  Logged out.\n"; return; }
        else cout << "  [!] Invalid choice.\n";
    }
}

void studentPortal() {
    while (true) {
        banner("STUDENT PORTAL");
        menuBox("STUDENT PANEL", {"1. Login", "2. Register Student", "3. Forgot password", "4. Back to Main Menu"});
        int c = readInt("  Choice: ");
        if (c == 1) { StudentAccount s; if (loginStudent(s)) studentDashboard(s); }
        else if (c == 2) registerStudent();
        else if (c == 3) forgotStudentPassword();
        else if (c == 4) return;
        else cout << "  [!] Invalid choice.\n";
    }
}
