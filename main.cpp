#include "common.h"
#include "Teacher/teacher.h"
#include "Student/student.h"
#include "Exam/exam.h"

// ---------------------- Main ---------------------------------
// ---------------------- Main ---------------------------------
int main() {
#ifdef _WIN32
    SetConsoleOutputCP(CP_UTF8);        // so the table borders display correctly
#endif
    checkExamFileVersion();
    while (true) {
        banner("ACADEMIC EXAM ROUTINE MANAGEMENT SYSTEM");
        menuBox("MAIN MENU", {"1. Teacher Portal", "2. Student Portal", "3. View Exam Routine", "4. Exit System"});
        int c = readInt("  Choice: ");
        if (c == 1) teacherPortal();
        else if (c == 2) studentPortal();
        else if (c == 3) showRoutine();
        else if (c == 4) { cout << "\n  Goodbye!\n\n"; break; }
        else cout << "  [!] Invalid choice.\n";
    }
    return 0;
}