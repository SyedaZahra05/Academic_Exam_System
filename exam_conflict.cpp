#include "exam.h"
#include "../Teacher/teacher.h"
#include "../Result/result.h"

void printExamDetails(const ExamNotice& e) {
    cout << "  Department : " << e.dept << "\n"
         << "  Batch      : " << e.batch << "\n"
         << "  Section    : " << e.section << "\n"
         << "  Course     : " << e.courseCode << " - " << e.courseName << " (" << e.examTitle << ")\n"
         << "  Date       : " << e.date << "\n"
         << "  Time       : " << to12h(e.examTime) << " - " << endTime12(e.examTime, e.duration) << "\n"
         << "  Room       : " << e.room << "\n"
         << "  Teacher    : " << e.teacherName << " (" << e.teacherID << ")\n";
}

vector<ExamNotice> batchConflicts(const string& dept, int batch, char sec, const string& date, int excludeID) {
    vector<ExamNotice> all = loadExams(), r;
    for (size_t i = 0; i < all.size(); i++)
        if (all[i].examID != excludeID && all[i].status != 1 && sameBatch(all[i], dept, batch, sec) && string(all[i].date) == date)
            r.push_back(all[i]);
    return r;
}

vector<ExamNotice> roomConflicts(const string& room, const string& date, const string& time24, int duration, int excludeID) {
    vector<ExamNotice> all = loadExams(), r;
    long long s = toMinutes(date, time24), e = s + duration;
    for (size_t i = 0; i < all.size(); i++)
        if (all[i].examID != excludeID && all[i].status != 1 && upper(all[i].room) == upper(room) &&
            startMin(all[i]) < e && s < endMin(all[i]))
            r.push_back(all[i]);
    return r;
}

void showWarning(const string& heading, const vector<ExamNotice>& list) {
    cout << "\n  " << rep("═", 64) << "\n  ⚠ WARNING!\n  " << heading << "\n";
    for (size_t i = 0; i < list.size(); i++) {
        cout << "  " << rep("─", 64) << "\n";
        printExamDetails(list[i]);
    }
    cout << "  " << rep("═", 64) << "\n";
}

// true = go ahead (no conflict, or the teacher chose to continue)
bool confirmBatchConflict(const string& dept, int batch, char sec, const string& date, int excludeID) {
    vector<ExamNotice> c = batchConflicts(dept, batch, sec, date, excludeID);
    if (c.empty()) return true;
    showWarning("There is already an exam for this batch on " + date + ":", c);
    return askYesNo("\n  Do you still want to schedule? (Y/N): ");
}

bool confirmRoomConflict(const string& room, const string& date, const string& time24, int duration, int excludeID) {
    vector<ExamNotice> c = roomConflicts(room, date, time24, duration, excludeID);
    if (c.empty()) return true;
    showWarning("Room " + room + " is already in use at that time:", c);
    return askYesNo("\n  Do you still want to schedule? (Y/N): ");
}
