#include "student.h"

bool loginStudent(StudentAccount& s) {
    banner("STUDENT LOGIN");
    while (true) {
        string id = readLine("  Student ID (0 to go back): ");
        if (id == "0") return false;
        string pw = readLine("  Password: ");
        if (studentExists(id, &s) && pw == s.password) {
            cout << "\n  [OK] Welcome, " << s.name << "!\n";
            return true;
        }
        cout << "  [!] Invalid ID or password. Enter again.\n";
    }
}
