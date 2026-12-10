// ============================================================
//  Academic Exam Routine Management System  (C++ Console App)  v4
//  Compile:  g++ -std=c++11 exam_routine_system_v4.cpp -o exam_system
//  Files:    teachers.dat, students.dat, exams.dat (binary), sms_log.txt
//  Dates: DD-MM-YYYY.  Times: 24-hour (14:30) or 12-hour (2:30 PM) input.
//  Tip: the console must support UTF-8 to draw the table borders
//       (Windows: this program switches the console to UTF-8 itself).
// ============================================================
// ------------------------------------------------------------
//  common.h - shared constants, structures and declarations
//  (code split from the original single-file project for GitHub teamwork)
// ------------------------------------------------------------
#ifndef COMMON_H
#define COMMON_H

#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <cstring>
#include <ctime>
#include <cstdio>
#include <cstdlib>
#include <algorithm>
#ifdef _WIN32
#define NOMINMAX
#include <windows.h>
#endif
using namespace std;

// File names (defined in common.cpp)
extern const char* TEACHER_FILE;
extern const char* STUDENT_FILE;
extern const char* EXAM_FILE;
extern const char* SMS_FILE;

const int SYLLABUS_MAX = 3000;   // characters (very long syllabus allowed)
const int UI_WIDTH = 110;

// ---------------------- Data Structures ----------------------
struct TeacherAccount {
    char teacherID[20];
    char password[20];
    char teacherName[50];
    char courseCode[15];
    char courseName[50];
};

struct StudentAccount {
    char studentID[20];
    char password[20];
    char name[50];
    char dept[15];
    int  batch;
    char section;
};

struct ExamNotice {
    int  examID;
    char dept[15];
    int  batch;
    char section;
    char courseCode[15];
    char courseName[50];
    char teacherID[20];
    char teacherName[50];
    char examTitle[20];
    char date[15];              // DD-MM-YYYY
    char examTime[10];          // HH:MM (24-hour, stored)
    int  duration;              // minutes
    char room[20];
    int  totalMarks;
    char syllabus[SYLLABUS_MAX];
    char pdfPath[100];
    bool isResultPublished;
    int  status;                // 0 = scheduled, 1 = cancelled, 2 = postponed
};

// ---------------------- Teacher: exams -----------------------
struct BatchSel { string dept; int batch; char section; bool set; };

// ---------------------- Shared function declarations (implemented in common.cpp) ----------------------
string rep(const string& s, int n);
string padR(const string& s, int w);
void banner(const string& title);
void sectionTitle(const string& t);
void menuBox(const string& title, const vector<string>& items);
string readLine(const string& prompt);
int readInt(const string& prompt);
void copyStr(char* dest, size_t size, const string& src);
string upper(string s);
string readNonEmpty(const string& prompt);
string readId(const string& prompt);
string readNewPassword(const string& label);
int readPositiveInt(const string& prompt);
char readSection(const string& prompt);
bool askYesNo(const string& prompt);
string todayDate();
bool validDate(const string& d);
int dateKey(const string& d);
long long daysFromCivil(int y, int m, int d);
long long toMinutes(const string& date, const string& time24);
long long nowMinutes();
bool parseTime(string s, string& out);
string minutesTo12h(int mins);
string to12h(const string& t24);
string endTime12(const char* t24, int duration);
string formatDuration(int m);
string readDate(const string& prompt, bool futureOnly);
string readExamTime(const string& prompt, const string& date, const string& keepValue = "");
int readDuration(const string& prompt, int keepValue = 0);
string readSyllabus();
vector<ExamNotice> loadExams();
void saveExams(const vector<ExamNotice>& v);
void appendExam(const ExamNotice& e);
vector<TeacherAccount> loadTeachers();
void saveTeachers(const vector<TeacherAccount>& v);
vector<StudentAccount> loadStudents();
void saveStudents(const vector<StudentAccount>& v);
void checkExamFileVersion();
void sendSimulatedSMS(const char* message);
bool sameBatch(const ExamNotice& e, const string& dept, int batch, char sec);
long long startMin(const ExamNotice& e);
long long endMin(const ExamNotice& e);
bool isPast(const ExamNotice& e);
bool examLess(const ExamNotice& a, const ExamNotice& b);
string statusText(const ExamNotice& e);
int pickExam(const string& prompt, const vector<ExamNotice>& list);
int findExam(const vector<ExamNotice>& all, int id);

#endif // COMMON_H
