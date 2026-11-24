#include "exam.h"
#include "../Teacher/teacher.h"
#include "../Result/result.h"

void cancelExam(const TeacherAccount& t) {
    banner("CANCEL EXAM");
    vector<ExamNotice> mine = teacherExamList(t.teacherID, true);
    if (mine.empty()) { cout << "  You have no upcoming exams to cancel.\n"; return; }
    sectionTitle("YOUR UPCOMING EXAMS");
    printExamTable(mine, t.teacherID, false);
    int id = pickExam("  Exam ID to cancel (0 to go back): ", mine);
    if (id == 0) return;
    if (!askYesNo("  Are you sure you want to cancel this exam? (Y/N): ")) {
        cout << "  Exam NOT cancelled.\n";
        return;
    }
    vector<ExamNotice> all = loadExams();
    int idx = findExam(all, id);
    if (idx < 0) return;
    all[idx].status = 1;
    saveExams(all);

    const ExamNotice& e = all[idx];
    char msg[500];
    snprintf(msg, sizeof(msg), "Exam CANCELLED: %s (%s), was on %s at %s, for %s Batch %d Sec %c.",
             e.courseName, e.examTitle, e.date, to12h(e.examTime).c_str(), e.dept, e.batch, e.section);
    sendSimulatedSMS(msg);
    cout << "\n  [OK] Exam cancelled. The date and room are free again.\n";
}
s