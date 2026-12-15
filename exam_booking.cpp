#include "exam.h"
#include "../Teacher/teacher.h"
#include "../Result/result.h"
int getNextExamID() {
    vector<ExamNotice> all = loadExams();
    int mx = 0;
    for (size_t i = 0; i < all.size(); i++)
        if (all[i].examID > mx) mx = all[i].examID;
    return mx + 1;
}

void bookExam(const TeacherAccount& t, const BatchSel& current) {
    banner("BOOK / CREATE EXAM");
    BatchSel b = batchToUse(current);
    displayRoutine(true, b.dept, b.batch, b.section, t.teacherID);   // show taken dates first
    cout << "\n  Booking for " << upper(b.dept) << " | Batch " << b.batch << " | Section " << (char)toupper(b.section) << "\n";

    string code = t.courseCode, cname = t.courseName;   // default = the teacher's own course
    string c = readLine("  Course code [" + code + "] (Enter to keep): ");
    if (!c.empty()) { code = c; cname = readNonEmpty("  Course name: "); }
    else cout << "  Course  : " << code << " - " << cname << "\n";

    string date;
    while (true) {
        date = readDate("  Exam date (DD-MM-YYYY, 0 to cancel): ", true);
        if (date.empty()) { cout << "  Booking cancelled.\n"; return; }
        if (confirmBatchConflict(b.dept, b.batch, b.section, date, 0)) break;   // warning, not a ban
        cout << "  Choose another date.\n";
    }

    string examTime, room; int duration;
    while (true) {
        examTime = readExamTime("  Exam time (e.g. 10:00 AM or 14:30): ", date);
        duration = readDuration("  Duration in minutes (e.g. 60, 90, 120): ");
        room = readNonEmpty("  Exam room (e.g. 307): ");
        if (confirmRoomConflict(room, date, examTime, duration, 0)) break;
        cout << "  Choose another time or room.\n";
    }

    ExamNotice e; memset(&e, 0, sizeof(e));
    e.examID = getNextExamID();
    copyStr(e.dept, sizeof(e.dept), upper(b.dept));
    e.batch = b.batch;
    e.section = (char)toupper(b.section);
    copyStr(e.courseCode, sizeof(e.courseCode), code);
    copyStr(e.courseName, sizeof(e.courseName), cname);
    copyStr(e.teacherID, sizeof(e.teacherID), t.teacherID);
    copyStr(e.teacherName, sizeof(e.teacherName), t.teacherName);
    copyStr(e.examTitle, sizeof(e.examTitle), readNonEmpty("  Exam title (e.g. Midterm): "));
    copyStr(e.date, sizeof(e.date), date);
    copyStr(e.examTime, sizeof(e.examTime), examTime);
    e.duration = duration;
    copyStr(e.room, sizeof(e.room), room);
    e.totalMarks = readPositiveInt("  Total marks: ");
    copyStr(e.syllabus, sizeof(e.syllabus), readSyllabus());
    e.isResultPublished = false;
    e.status = 0;

    appendExam(e);   // saved instantly -> routine updates immediately

    char msg[500];
    snprintf(msg, sizeof(msg), "New exam: %s %s (%s) on %s at %s (%s), Room %s, for %s Batch %d Sec %c. Marks: %d.",
             e.courseCode, e.courseName, e.examTitle, e.date, to12h(e.examTime).c_str(),
             formatDuration(e.duration).c_str(), e.room, e.dept, e.batch, e.section, e.totalMarks);
    sendSimulatedSMS(msg);
    cout << "\n  [OK] Exam booked (ID " << e.examID << "). The routine has been updated.\n";
}
