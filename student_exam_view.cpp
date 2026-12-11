#include "student.h"
#include "../Exam/exam.h"

vector<ExamNotice> studentExams(const StudentAccount& s) {   // all exams of the batch, any date
    vector<ExamNotice> all = loadExams(), r;
    for (size_t i = 0; i < all.size(); i++)
        if (sameBatch(all[i], s.dept, s.batch, s.section)) r.push_back(all[i]);
    return r;
}

void checkSyllabus(const StudentAccount& s) {
    banner("SYLLABUS");
    vector<ExamNotice> mine = studentExams(s), shown;
    for (size_t i = 0; i < mine.size(); i++) if (mine[i].status != 1 && !isPast(mine[i])) shown.push_back(mine[i]);
    if (shown.empty()) { cout << "  No upcoming exams for your batch.\n"; return; }
    printExamTable(shown, "", false);
    while (true) {
        int id = readInt("  Enter Exam ID (0 to cancel): ");
        if (id == 0) return;
        int idx = findExam(shown, id);
        if (idx < 0) { cout << "  [!] No such exam in your routine. Enter again.\n"; continue; }
        const ExamNotice& e = shown[idx];
        cout << "\n  SYLLABUS: " << e.courseCode << " - " << e.courseName << " (" << e.examTitle << ")\n"
             << "  Teacher : " << e.teacherName << "\n"
             << "  When    : " << e.date << ", " << to12h(e.examTime) << " - " << endTime12(e.examTime, e.duration)
             << "   Room: " << e.room << "   Marks: " << e.totalMarks << "\n"
             << "  " << rep("─", 70) << "\n  ";
        for (const char* p = e.syllabus; *p; p++) {
            cout << *p;
            if (*p == '\n') cout << "  ";
        }
        cout << "\n  " << rep("─", 70) << "\n";
        return;
    }
}
