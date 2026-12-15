#include "teacher.h"

void setTeacherPassword(const string& id, const string& pw) {
    vector<TeacherAccount> v = loadTeachers();
    for (size_t i = 0; i < v.size(); i++)
        if (id == v[i].teacherID) copyStr(v[i].password, sizeof(v[i].password), pw);
    saveTeachers(v);
}

void changeTeacherPassword(TeacherAccount& t) {
    banner("CHANGE PASSWORD");
    while (true) {
        string old = readLine("  Current password (0 to cancel): ");
        if (old == "0") return;
        if (old == t.password) break;
        cout << "  [!] Wrong password. Enter again.\n";
    }
    string np = readNewPassword("New password");
    setTeacherPassword(t.teacherID, np);
    copyStr(t.password, sizeof(t.password), np);
    cout << "\n  [OK] Password changed.\n";
}

void forgotTeacherPassword() {
    banner("FORGOT PASSWORD (TEACHER)");
    if (!askTeacherSecret()) return;
    string id;
    while (true) {
        id = readLine("  Your Teacher ID (0 to cancel): ");
        if (id == "0") return;
        if (teacherExists(id)) break;
        cout << "  [!] No teacher with that ID. Enter again.\n";
    }
    setTeacherPassword(id, readNewPassword("New password"));
    cout << "\n  [OK] Password reset. You can log in with the new password.\n";
}
