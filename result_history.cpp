#include "result.h"
#include "../Exam/exam.h"

// Exam history: finished exams and cancelled exams, with result status
void showHistory(const vector<ExamNotice>& all, const string& markTeacherID, bool listResults) {
    vector<ExamNotice> h;
    for (size_t i = 0; i < all.size(); i++) if (isPast(all[i]) || all[i].status == 1) h.push_back(all[i]);
    if (h.empty()) { cout << "  No past exams yet.\n"; return; }
    printExamTable(h, markTeacherID, true);
    if (!listResults) return;
    sort(h.begin(), h.end(), examLess);
    for (size_t i = 0; i < h.size(); i++) {
        if (h[i].status == 1) continue;
        cout << "\n  Exam " << h[i].examID << " | " << h[i].courseCode << " - " << h[i].courseName << " (" << h[i].examTitle << ")\n"
             << "  Result: " << resultText(h[i]) << "\n";
        if (h[i].isResultPublished) cout << "  PDF: " << h[i].pdfPath << "\n";
    }
}
