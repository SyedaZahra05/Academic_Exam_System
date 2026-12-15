// student.h - Student module declarations (Member 2)
#ifndef STUDENT_H
#define STUDENT_H

#include "../common.h"

bool studentExists(const string& id, StudentAccount* out = 0);
void registerStudent();
bool loginStudent(StudentAccount& s);
void setStudentPassword(const string& id, const string& pw);
void changeStudentPassword(StudentAccount& s);
void forgotStudentPassword();
vector<ExamNotice> studentExams(const StudentAccount& s);
void checkSyllabus(const StudentAccount& s);
void studentDashboard(StudentAccount& s);
void studentPortal();

#endif // STUDENT_H
