#include "result.h"
#include "../Exam/exam.h"
#include "../Teacher/teacher.h"

void uploadResult(const TeacherAccount& t) {
    banner("UPLOAD / ATTACH RESULT");
    vector<ExamNotice> mine = teacherExamList(t.teacherID, false);   // includes exams already held
    if (mine.empty()) { cout << "  You have no exams.\n"; return; }
    sectionTitle("YOUR EXAMS (past and upcoming)");
    printExamTable(mine, t.teacherID, true);
    int id = pickExam("  Exam ID to upload result for (0 to cancel): ", mine);
    if (id == 0) return;

    vector<ExamNotice> all = loadExams();
    int idx = findExam(all, id);
    if (idx < 0) return;
    if (all[idx].isResultPublished &&
        !askYesNo("  A result is already published (" + string(all[idx].pdfPath) + "). Replace it? (Y/N): ")) {
        cout << "  Result not changed.\n";
        return;
    }
    copyStr(all[idx].pdfPath, sizeof(all[idx].pdfPath), readNonEmpty("  PDF file name/path of result: "));
    all[idx].isResultPublished = true;
    saveExams(all);

    char msg[500];
    snprintf(msg, sizeof(msg), "Result published: %s (%s) %s Batch %d Sec %c.",
             all[idx].courseName, all[idx].examTitle, all[idx].dept, all[idx].batch, all[idx].section);
    sendSimulatedSMS(msg);
    cout << "\n  [OK] Result published.\n";
}
