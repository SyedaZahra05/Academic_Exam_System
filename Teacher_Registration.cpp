#include "teacher.h"

// Only teachers who know this code can register / reset a password in the Teacher Portal
const string TEACHER_SECRET_CODE = "TEACH@2026";   // <-- change this

// ---------------------- Teacher: accounts --------------------
bool teacherExists(const string& id, TeacherAccount* out /* = 0 */) {
    vector<TeacherAccount> v = loadTeachers();
    for (size_t i = 0; i < v.size(); i++)
        if (id == v[i].teacherID) { if (out) *out = v[i]; return true; }
    return false;
}

bool askTeacherSecret() {                         // false = user went back
    while (true) {
        string code = readLine("  Enter teacher secret code (0 to go back): ");
        if (code == "0") return false;
        if (code == TEACHER_SECRET_CODE) return true;
        cout << "  [!] Wrong secret code. Enter again.\n";
    }
}

void registerTeacher() {
    banner("REGISTER TEACHER");
    if (!askTeacherSecret()) return;               // students cannot register as teachers
    TeacherAccount t; memset(&t, 0, sizeof(t));
    string id;
    while (true) {
        id = readId("  Teacher ID (0 to cancel): ");
        if (id == "0") return;
        if (!teacherExists(id)) break;
        cout << "  [!] Teacher ID already exists. Enter a different ID.\n";
    }
    copyStr(t.teacherID, sizeof(t.teacherID), id);
    copyStr(t.password, sizeof(t.password), readNewPassword("Password"));
    copyStr(t.teacherName, sizeof(t.teacherName), readNonEmpty("  Full name: "));
    copyStr(t.courseCode, sizeof(t.courseCode), readNonEmpty("  Course code: "));
    copyStr(t.courseName, sizeof(t.courseName), readNonEmpty("  Course name: "));
    ofstream out(TEACHER_FILE, ios::binary | ios::app);
    out.write((char*)&t, sizeof(t));
    cout << "\n  [OK] Teacher registered successfully. You can log in now.\n";
}
