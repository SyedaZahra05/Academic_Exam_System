#include "student.h"

// ---------------------- Student operations -------------------
bool studentExists(const string& id, StudentAccount* out /* = 0 */) {
    vector<StudentAccount> v = loadStudents();
    for (size_t i = 0; i < v.size(); i++)
        if (id == v[i].studentID) { if (out) *out = v[i]; return true; }
    return false;
}

void registerStudent() {
    banner("REGISTER STUDENT");
    StudentAccount s; memset(&s, 0, sizeof(s));
    string id;
    while (true) {
        id = readId("  Student ID (0 to cancel): ");
        if (id == "0") return;
        if (!studentExists(id)) break;
        cout << "  [!] Student ID already exists. Enter a different ID.\n";
    }
    copyStr(s.studentID, sizeof(s.studentID), id);
    copyStr(s.password, sizeof(s.password), readNewPassword("Password"));
    copyStr(s.name, sizeof(s.name), readNonEmpty("  Full name: "));
    copyStr(s.dept, sizeof(s.dept), upper(readNonEmpty("  Department: ")));
    s.batch = readPositiveInt("  Batch: ");
    s.section = readSection("  Section: ");
    ofstream out(STUDENT_FILE, ios::binary | ios::app);
    out.write((char*)&s, sizeof(s));
    cout << "\n  [OK] Student registered successfully. You can log in now.\n";
}
