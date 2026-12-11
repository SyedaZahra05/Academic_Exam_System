#ifndef EXAM_H
#define EXAM_H

#include "../common.h"

int getNextExamID();
void bookExam(const TeacherAccount& t, const BatchSel& current);
void editExam(const TeacherAccount& t);
void postponeExam(const TeacherAccount& t);
void cancelExam(const TeacherAccount& t);
void printExamDetails(const ExamNotice& e);
vector<ExamNotice> batchConflicts(const string& dept, int batch, char sec, const string& date, int excludeID);
vector<ExamNotice> roomConflicts(const string& room, const string& date, const string& time24, int duration, int excludeID);
void showWarning(const string& heading, const vector<ExamNotice>& list);
bool confirmBatchConflict(const string& dept, int batch, char sec, const string& date, int excludeID);
bool confirmRoomConflict(const string& room, const string& date, const string& time24, int duration, int excludeID);
string tblLine(const vector<int>& w, const char* l, const char* m, const char* r);
string tblRow(const vector<int>& w, const vector<string>& c);
void printExamTable(vector<ExamNotice> list, const string& markTeacherID, bool historyMode);
void displayRoutine(bool filter, const string& dept, int batch, char sec, const string& markTeacherID);
void showRoutine();

#endif