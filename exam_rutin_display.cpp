#include "exam.h"
#include "../Teacher/teacher.h"
#include "../Result/result.h"
string tblLine(const vector<int>& w, const char* l, const char* m, const char* r) {
    string s = "  "; s += l;
    for (size_t i = 0; i < w.size(); i++) { s += rep("═", w[i] + 2); s += (i + 1 < w.size()) ? m : r; }
    return s;
}

string tblRow(const vector<int>& w, const vector<string>& c) {
    string s = "  ║";
    for (size_t i = 0; i < w.size(); i++) s += " " + padR(c[i], w[i]) + " ║";
    return s;
}


void printExamTable(vector<ExamNotice> list, const string& markTeacherID, bool historyMode) {
    sort(list.begin(), list.end(), examLess);
    vector<string> hdr; vector<int> w;
    if (!historyMode) {
        const char* h[] = {"ID", "Batch", "Course", "Title", "Date", "Time", "Dur", "Room", "Marks", "Status"};
        int ww[] = {4, 9, 7, 9, 10, 8, 7, 5, 5, 9};
        hdr.assign(h, h + 10); w.assign(ww, ww + 10);
    } else {
        const char* h[] = {"ID", "Batch", "Course", "Title", "Date", "Time", "Room", "Marks", "Status", "Result"};
        int ww[] = {4, 9, 7, 9, 10, 8, 5, 5, 9, 13};
        hdr.assign(h, h + 10); w.assign(ww, ww + 10);
    }
    cout << tblLine(w, "╔", "╦", "╗") << "\n" << tblRow(w, hdr) << "\n" << tblLine(w, "╠", "╬", "╣") << "\n";
    for (size_t i = 0; i < list.size(); i++) {
        const ExamNotice& e = list[i];
        char id[20], batch[40];
        bool mine = !markTeacherID.empty() && markTeacherID == e.teacherID;
        snprintf(id, sizeof(id), "%d%s", e.examID, mine ? "*" : "");
        snprintf(batch, sizeof(batch), "%s-%d-%c", e.dept, e.batch, e.section);
        vector<string> c;
        c.push_back(id); c.push_back(batch); c.push_back(e.courseCode); c.push_back(e.examTitle);
        c.push_back(e.date); c.push_back(to12h(e.examTime));
        if (!historyMode) {
            c.push_back(formatDuration(e.duration)); c.push_back(e.room);
            char mk[16]; snprintf(mk, sizeof(mk), "%d", e.totalMarks); c.push_back(mk);
            c.push_back(statusText(e));
        } else {
            c.push_back(e.room);
            char mk[16]; snprintf(mk, sizeof(mk), "%d", e.totalMarks); c.push_back(mk);
            c.push_back(statusText(e)); c.push_back(resultText(e));
        }
        cout << tblRow(w, c) << "\n";
    }
    cout << tblLine(w, "╚", "╩", "╝") << "\n";
}

void displayRoutine(bool filter, const string& dept, int batch, char sec, const string& markTeacherID) {
    vector<ExamNotice> all = loadExams(), r;
    for (size_t i = 0; i < all.size(); i++)
        if (!isPast(all[i]) && (!filter || sameBatch(all[i], dept, batch, sec))) r.push_back(all[i]);

    if (filter) {
        char t[120];
        snprintf(t, sizeof(t), "EXAM ROUTINE : %s | Batch %d | Section %c", upper(dept).c_str(), batch, (char)toupper(sec));
        sectionTitle(t);
    } else sectionTitle("EXAM ROUTINE : ALL BATCHES");

    if (r.empty()) { cout << "  No upcoming exams.\n"; return; }
    printExamTable(r, markTeacherID, false);
    cout << "  " << r.size() << " upcoming exam(s)." << (markTeacherID.empty() ? "" : "   (* = your exam)") << "\n";
}

void showRoutine() { 
    banner("VIEW EXAM ROUTINE");
    string dept = readNonEmpty("  Enter department: ");
    int batch = readPositiveInt("  Enter batch: ");
    char sec = readSection("  Enter section: ");
    displayRoutine(true, dept, batch, sec, "");
}
