#include "teacher.h"

bool loginTeacher(TeacherAccount& t) {
    banner("TEACHER LOGIN");
    while (true) {
        string id = readLine("  Teacher ID (0 to go back): ");
        if (id == "0") return false;
        string pw = readLine("  Password: ");
        if (teacherExists(id, &t) && pw == t.password) {
            cout << "\n  [OK] Welcome, " << t.teacherName << "!\n";
            return true;
        }
        cout << "  [!] Invalid ID or password. Enter again.\n";
    }
}
