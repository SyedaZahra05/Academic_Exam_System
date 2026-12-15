#include "student.h"

void setStudentPassword(const string& id, const string& pw) {
    vector<StudentAccount> v = loadStudents();
    for (size_t i = 0; i < v.size(); i++)
        if (id == v[i].studentID) copyStr(v[i].password, sizeof(v[i].password), pw);
    saveStudents(v);
}

void changeStudentPassword(StudentAccount& s) {
    banner("CHANGE PASSWORD");
    while (true) {
        string old = readLine("  Current password (0 to cancel): ");
        if (old == "0") return;
        if (old == s.password) break;
        cout << "  [!] Wrong password. Enter again.\n";
    }
    string np = readNewPassword("New password");
    setStudentPassword(s.studentID, np);
    copyStr(s.password, sizeof(s.password), np);
    cout << "\n  [OK] Password changed.\n";
}

// Student proves who they are with ID + full name + department + batch
void forgotStudentPassword() {
    banner("FORGOT PASSWORD (STUDENT)");
    while (true) {
        string id = readLine("  Your Student ID (0 to cancel): ");
        if (id == "0") return;
        StudentAccount s;
        if (!studentExists(id, &s)) { cout << "  [!] No student with that ID. Enter again.\n"; continue; }
        while (true) {
            string name = readLine("  Your full name as registered (0 to cancel): ");
            if (name == "0") return;
            string dept = readNonEmpty("  Your department: ");
            int batch = readPositiveInt("  Your batch: ");
            if (upper(name) == upper(s.name) && upper(dept) == upper(s.dept) && batch == s.batch) {
                setStudentPassword(id, readNewPassword("New password"));
                cout << "\n  [OK] Password reset. You can log in with the new password.\n";
                return;
            }
            cout << "  [!] Those details do not match this account. Enter again.\n";
        }
    }
}
