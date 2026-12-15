#include "exam.h"
#include "../Teacher/teacher.h"
#include "../Result/result.h"

void editExam(const TeacherAccount& t) {
    banner("EDIT EXAM");
    vector<ExamNotice> mine = teacherExamList(t.teacherID, true);
    if (mine.empty()) { cout << "  You have no upcoming exams to edit.\n"; return; }
    sectionTitle("YOUR UPCOMING EXAMS");
    printExamTable(mine, t.teacherID, false);
    int id = pickExam("  Exam ID to edit (0 to cancel): ", mine);
    if (id == 0) return;

    bool changed = false;
    while (true) {
        vector<ExamNotice> all = loadExams();
        int idx = findExam(all, id);
        if (idx < 0) return;
        ExamNotice& e = all[idx];
        sectionTitle("CURRENT DETAILS OF EXAM " + to_string(id));
        printExamDetails(e);
        cout << "  Title      : " << e.examTitle << "\n  Marks      : " << e.totalMarks
             << "\n  Duration   : " << formatDuration(e.duration) << "\n  Syllabus   : " << strlen(e.syllabus) << " characters\n";
        menuBox("WHAT DO YOU WANT TO EDIT?", {"1. Exam title", "2. Total marks", "3. Duration", "4. Room",
                                              "5. Syllabus", "6. Done (date/time: use Postpone)"});
        int c = readInt("  Choice: ");
        if (c == 6) break;
        if (c == 1) {
            copyStr(e.examTitle, sizeof(e.examTitle), readNonEmpty("  New exam title: "));
            saveExams(all); changed = true; cout << "  [OK] Title updated.\n";
        } else if (c == 2) {
            e.totalMarks = readPositiveInt("  New total marks: ");
            saveExams(all); changed = true; cout << "  [OK] Marks updated.\n";
        } else if (c == 3) {
            int d = readDuration("  New duration in minutes (Enter = keep " + formatDuration(e.duration) + "): ", e.duration);
            if (confirmRoomConflict(e.room, e.date, e.examTime, d, e.examID)) {
                e.duration = d; saveExams(all); changed = true; cout << "  [OK] Duration updated.\n";
            } else cout << "  Duration not changed.\n";
        } else if (c == 4) {
            string r = readNonEmpty("  New room: ");
            if (confirmRoomConflict(r, e.date, e.examTime, e.duration, e.examID)) {
                copyStr(e.room, sizeof(e.room), r); saveExams(all); changed = true; cout << "  [OK] Room updated.\n";
            } else cout << "  Room not changed.\n";
        } else if (c == 5) {
            copyStr(e.syllabus, sizeof(e.syllabus), readSyllabus());
            saveExams(all); changed = true; cout << "  [OK] Syllabus updated.\n";
        } else cout << "  [!] Invalid choice.\n";
    }
    if (changed) {
        vector<ExamNotice> all = loadExams();
        int idx = findExam(all, id);
        if (idx >= 0) {
            const ExamNotice& e = all[idx];
            char msg[500];
            snprintf(msg, sizeof(msg), "Exam UPDATED: %s (%s) on %s at %s (%s), Room %s, Marks %d, for %s Batch %d Sec %c.",
                     e.courseName, e.examTitle, e.date, to12h(e.examTime).c_str(), formatDuration(e.duration).c_str(),
                     e.room, e.totalMarks, e.dept, e.batch, e.section);
            sendSimulatedSMS(msg);
        }
    }
}
