#include "teacher.h"
#include "../Exam/exam.h"
#include "../Result/result.h"

// This teacher's exams that are not cancelled. upcomingOnly = only exams not finished yet.
vector<ExamNotice> teacherExamList(const string& teacherID, bool upcomingOnly) {
    vector<ExamNotice> all = loadExams(), r;
    for (size_t i = 0; i < all.size(); i++)
        if (teacherID == all[i].teacherID && all[i].status != 1 && (!upcomingOnly || !isPast(all[i])))
            r.push_back(all[i]);
    return r;
}

void teacherDashboard(TeacherAccount& t) {
    BatchSel b = {"", 0, 'A', false};
    while (true) {
        banner("TEACHER DASHBOARD");
        cout << "  Teacher : " << t.teacherName << " (" << t.teacherID << ")\n"
             << "  Course  : " << t.courseCode << " - " << t.courseName << "\n"
             << "  Today   : " << todayDate() << "\n";

        // The routine is shown immediately, every time, without asking
        displayRoutine(b.set, b.dept, b.batch, b.section, t.teacherID);

        menuBox("TEACHER MENU", {
            "1.  Filter routine by batch (or show all)",
            "2.  Check date free",
            "3.  Book / create exam",
            "4.  Edit exam",
            "5.  Postpone exam",
            "6.  Cancel exam",
            "7.  Upload result",
            "8.  Exam history & results",
            "9.  Change password",
            "10. Logout" });
        int c = readInt("  Choice: ");
        if (c == 1) {
            string d = readLine("  Department (just press Enter to show ALL batches): ");
            if (d.empty()) b.set = false;
            else {
                b.dept = d;
                b.batch = readPositiveInt("  Enter batch: ");
                b.section = readSection("  Enter section: ");
                b.set = true;
            }
        }
        else if (c == 2) {
            BatchSel u = batchToUse(b);
            string d = readDate("  Date to check (DD-MM-YYYY, 0 to cancel): ", false);
            if (!d.empty()) {
                vector<ExamNotice> cf = batchConflicts(u.dept, u.batch, u.section, d, 0);
                if (cf.empty()) cout << "\n  [OK] " << d << " is FREE for this batch.\n";
                else showWarning("There is already an exam for this batch on " + d + ":", cf);
            }
        }
        else if (c == 3) bookExam(t, b);
        else if (c == 4) editExam(t);
        else if (c == 5) postponeExam(t);
        else if (c == 6) cancelExam(t);
        else if (c == 7) uploadResult(t);
        else if (c == 8) {
            banner("EXAM HISTORY & RESULTS");
            vector<ExamNotice> all = loadExams(), mine;
            for (size_t i = 0; i < all.size(); i++) if (t.teacherID == string(all[i].teacherID)) mine.push_back(all[i]);
            showHistory(mine, t.teacherID, true);
        }
        else if (c == 9) changeTeacherPassword(t);
        else if (c == 10) { cout << "  Logged out.\n"; return; }
        else cout << "  [!] Invalid choice.\n";
    }
}

void teacherPortal() {
    while (true) {
        banner("TEACHER PORTAL");
        menuBox("TEACHER PANEL", {"1. Login", "2. Register Teacher", "3. Forgot password", "4. Back to Main Menu"});
        int c = readInt("  Choice: ");
        if (c == 1) { TeacherAccount t; if (loginTeacher(t)) teacherDashboard(t); }
        else if (c == 2) registerTeacher();
        else if (c == 3) forgotTeacherPassword();
        else if (c == 4) return;
        else cout << "  [!] Invalid choice.\n";
    }
}
