#include "exam.h"
#include "../Teacher/teacher.h"
#include "../Result/result.h"

void postponeExam(const TeacherAccount& t) {
    banner("POSTPONE / RESCHEDULE EXAM");
    vector<ExamNotice> mine = teacherExamList(t.teacherID, true);
    if (mine.empty()) { cout << "  You have no upcoming exams to postpone.\n"; return; }
    sectionTitle("YOUR UPCOMING EXAMS");
    printExamTable(mine, t.teacherID, false);
    int id = pickExam("  Exam ID to postpone (0 to cancel): ", mine);
    if (id == 0) return;

    vector<ExamNotice> all = loadExams();
    int idx = findExam(all, id);
    if (idx < 0) return;
    ExamNotice& e = all[idx];

    string newDate;
    while (true) {
        newDate = readDate("  New date (DD-MM-YYYY, 0 to cancel): ", true);
        if (newDate.empty()) { cout << "  Postpone cancelled.\n"; return; }
        if (confirmBatchConflict(e.dept, e.batch, e.section, newDate, e.examID)) break;
        cout << "  Choose another date.\n";
    }
    string newTime, newRoom;
    while (true) {
        newTime = readExamTime("  New time (Enter = keep " + to12h(e.examTime) + "): ", newDate, e.examTime);
        string r = readLine("  Room (Enter = keep " + string(e.room) + "): ");
        newRoom = r.empty() ? string(e.room) : r;
        if (confirmRoomConflict(newRoom, newDate, newTime, e.duration, e.examID)) break;
        cout << "  Choose another time or room.\n";
    }
    if (newDate == e.date && newTime == e.examTime && upper(newRoom) == upper(e.room)) {
        cout << "  [!] Nothing changed. Exam stays as it was.\n";
        return;
    }

    string oldDate = e.date, oldTime = to12h(e.examTime);
    copyStr(e.date, sizeof(e.date), newDate);
    copyStr(e.examTime, sizeof(e.examTime), newTime);
    copyStr(e.room, sizeof(e.room), newRoom);
    e.status = 2;
    saveExams(all);   // routine updated instantly

    char msg[500];
    snprintf(msg, sizeof(msg), "Exam POSTPONED: %s (%s) moved from %s %s to %s at %s, Room %s, for %s Batch %d Sec %c.",
             e.courseName, e.examTitle, oldDate.c_str(), oldTime.c_str(), e.date, to12h(e.examTime).c_str(), e.room,
             e.dept, e.batch, e.section);
    sendSimulatedSMS(msg);
    cout << "\n  [OK] Exam postponed. The routine has been updated.\n";
}
