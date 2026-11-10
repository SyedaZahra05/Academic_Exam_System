#ifndef RESULT_H
#define RESULT_H

#include "../common.h"

string resultText(const ExamNotice& e);
void uploadResult(const TeacherAccount& t);
void showHistory(const vector<ExamNotice>& all, const string& markTeacherID, bool listResults);

#endif // RESULT_H
