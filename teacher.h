// teacher.h - Teacher module declarations (Member 1)
#ifndef TEACHER_H
#define TEACHER_H

#include "../common.h"

bool teacherExists(const string& id, TeacherAccount* out = 0);
bool askTeacherSecret();
void registerTeacher();
bool loginTeacher(TeacherAccount& t);
void setTeacherPassword(const string& id, const string& pw);
void changeTeacherPassword(TeacherAccount& t);
void forgotTeacherPassword();
void selectBatch(BatchSel& b);
BatchSel batchToUse(const BatchSel& current);
vector<ExamNotice> teacherExamList(const string& teacherID, bool upcomingOnly);
void teacherDashboard(TeacherAccount& t);
void teacherPortal();

#endif // TEACHER_H
