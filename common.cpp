#include "common.h"

const char* TEACHER_FILE = "teachers.dat";
const char* STUDENT_FILE = "students.dat";
const char* EXAM_FILE    = "exams.dat";
const char* SMS_FILE     = "sms_log.txt";

// ---------------------- Screen helpers -----------------------
string rep(const string& s, int n) { string r; for (int i = 0; i < n; i++) r += s; return r; }

string padR(const string& s, int w) {
    string t = ((int)s.size() > w) ? s.substr(0, w) : s;
    return t + string(w - (int)t.size(), ' ');
}

void banner(const string& title) {
    int inner = UI_WIDTH - 2;
    int pad = (inner - (int)title.size()) / 2; if (pad < 0) pad = 0;
    int rest = inner - pad - (int)title.size(); if (rest < 0) rest = 0;
    cout << "\n╔" << rep("═", inner) << "╗\n"
         << "║" << string(pad, ' ') << title << string(rest, ' ') << "║\n"
         << "╚" << rep("═", inner) << "╝\n";
}

void sectionTitle(const string& t) {
    cout << "\n  ▶ " << t << "\n  " << rep("─", (int)t.size() + 2) << "\n";
}

void menuBox(const string& title, const vector<string>& items) {
    size_t w = title.size();
    for (size_t i = 0; i < items.size(); i++) w = max(w, items[i].size());
    int W = (int)w + 4;
    cout << "\n  ┌" << rep("─", W) << "┐\n"
         << "  │ " << padR(title, W - 1) << "│\n"
         << "  ├" << rep("─", W) << "┤\n";
    for (size_t i = 0; i < items.size(); i++)
        cout << "  │  " << padR(items[i], W - 2) << "│\n";
    cout << "  └" << rep("─", W) << "┘\n";
}

// ---------------------- Input helpers ------------------------
string readLine(const string& prompt) {
    string s;
    cout << prompt;
    if (!getline(cin, s)) { cout << "\n  Input closed. Exiting.\n"; exit(0); }
    return s;
}

int readInt(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty() && s.size() <= 9 && s.find_first_not_of("0123456789") == string::npos)
            return atoi(s.c_str());
        cout << "  [!] Please enter a valid number (up to 9 digits).\n";
    }
}

void copyStr(char* dest, size_t size, const string& src) {
    memset(dest, 0, size);
    strncpy(dest, src.c_str(), size - 1);
}

string upper(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = toupper((unsigned char)s[i]);
    return s;
}

string readNonEmpty(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (!s.empty()) return s;
        cout << "  [!] This field cannot be empty. Enter again.\n";
    }
}

string readId(const string& prompt) {            // IDs are stored in 19 characters
    while (true) {
        string s = readNonEmpty(prompt);
        if (s.size() <= 19) return s;
        cout << "  [!] Too long (maximum 19 characters). Enter again.\n";
    }
}

string readNewPassword(const string& label) {    // asks twice, maximum 19 characters
    while (true) {
        string p = readNonEmpty("  " + label + ": ");
        if (p.size() > 19) { cout << "  [!] Too long (maximum 19 characters). Enter again.\n"; continue; }
        if (readLine("  Confirm " + label + ": ") == p) return p;
        cout << "  [!] Passwords do not match. Enter again.\n";
    }
}

int readPositiveInt(const string& prompt) {
    while (true) {
        int n = readInt(prompt);
        if (n > 0) return n;
        cout << "  [!] Value must be greater than 0. Enter again.\n";
    }
}

char readSection(const string& prompt) {
    while (true) {
        string s = readLine(prompt);
        if (s.size() == 1 && isalpha((unsigned char)s[0])) return (char)toupper(s[0]);
        cout << "  [!] Section must be a single letter (A-Z). Enter again.\n";
    }
}

bool askYesNo(const string& prompt) {
    while (true) {
        string s = upper(readLine(prompt));
        if (s == "Y" || s == "YES") return true;
        if (s == "N" || s == "NO") return false;
        cout << "  [!] Please type Y or N.\n";
    }
}

// ---------------------- Date / time helpers ------------------
string todayDate() {                        // DD-MM-YYYY
    time_t t = time(0);
    tm* lt = localtime(&t);
    char buf[15];
    strftime(buf, sizeof(buf), "%d-%m-%Y", lt);
    return string(buf);
}

bool validDate(const string& d) {           // DD-MM-YYYY
    if (d.size() != 10 || d[2] != '-' || d[5] != '-') return false;
    for (int i = 0; i < 10; i++) {
        if (i == 2 || i == 5) continue;
        if (!isdigit((unsigned char)d[i])) return false;
    }
    int day = atoi(d.substr(0, 2).c_str());
    int m   = atoi(d.substr(3, 2).c_str());
    int y   = atoi(d.substr(6, 4).c_str());
    if (y < 2000 || m < 1 || m > 12 || day < 1) return false;
    int dim[] = {31, 28, 31, 30, 31, 30, 31, 31, 30, 31, 30, 31};
    bool leap = (y % 4 == 0 && y % 100 != 0) || (y % 400 == 0);
    return day <= dim[m - 1] + ((m == 2 && leap) ? 1 : 0);
}

int dateKey(const string& d) {              // DD-MM-YYYY -> YYYYMMDD (for comparing)
    return atoi(d.substr(6, 4).c_str()) * 10000 + atoi(d.substr(3, 2).c_str()) * 100 + atoi(d.substr(0, 2).c_str());
}

long long daysFromCivil(int y, int m, int d) {
    y -= m <= 2;
    long long era = (y >= 0 ? y : y - 399) / 400;
    long long yoe = y - era * 400;
    long long doy = (153 * (m + (m > 2 ? -3 : 9)) + 2) / 5 + d - 1;
    long long doe = yoe * 365 + yoe / 4 - yoe / 100 + doy;
    return era * 146097 + doe - 719468;
}

// Minutes since 1970 for a date (DD-MM-YYYY) and time (HH:MM). Used for overlap / past checks.
long long toMinutes(const string& date, const string& time24) {
    long long days = daysFromCivil(atoi(date.substr(6, 4).c_str()), atoi(date.substr(3, 2).c_str()), atoi(date.substr(0, 2).c_str()));
    return days * 1440 + atoi(time24.substr(0, 2).c_str()) * 60 + atoi(time24.substr(3, 2).c_str());
}

long long nowMinutes() {
    time_t t = time(0);
    tm* lt = localtime(&t);
    char d[15], h[10];
    strftime(d, sizeof(d), "%d-%m-%Y", lt);
    strftime(h, sizeof(h), "%H:%M", lt);
    return toMinutes(d, h);
}

// Accepts 14:30, 9:30, 2:30 PM, 02:30pm ... and returns "HH:MM" (24-hour)
bool parseTime(string s, string& out) {
    size_t b = s.find_first_not_of(" \t"), e = s.find_last_not_of(" \t");
    if (b == string::npos) return false;
    s = upper(s.substr(b, e - b + 1));
    int ampm = 0;                                          // 0 none, 1 AM, 2 PM
    if (s.size() >= 2) {
        string suf = s.substr(s.size() - 2);
        if (suf == "AM" || suf == "PM") {
            ampm = (suf == "AM") ? 1 : 2;
            s = s.substr(0, s.size() - 2);
            while (!s.empty() && s[s.size() - 1] == ' ') s.erase(s.size() - 1);
        }
    }
    size_t colon = s.find(':');
    if (colon == string::npos || colon < 1 || colon > 2 || s.size() - colon - 1 != 2) return false;
    for (size_t i = 0; i < s.size(); i++)
        if (i != colon && !isdigit((unsigned char)s[i])) return false;
    int h = atoi(s.substr(0, colon).c_str()), m = atoi(s.substr(colon + 1).c_str());
    if (m > 59) return false;
    if (ampm) {
        if (h < 1 || h > 12) return false;
        if (ampm == 1) h = (h == 12) ? 0 : h; else h = (h == 12) ? 12 : h + 12;
    } else if (h > 23) return false;
    char buf[32];
    snprintf(buf, sizeof(buf), "%02d:%02d", h, m);
    out = buf;
    return true;
}

string minutesTo12h(int mins) {              // minutes after midnight -> "02:30 PM"
    mins = ((mins % 1440) + 1440) % 1440;
    int h = mins / 60, m = mins % 60;
    int h12 = h % 12; if (h12 == 0) h12 = 12;
    char buf[16];
    snprintf(buf, sizeof(buf), "%02d:%02d %s", h12, m, h >= 12 ? "PM" : "AM");
    return buf;
}

string to12h(const string& t24) { return minutesTo12h(atoi(t24.substr(0, 2).c_str()) * 60 + atoi(t24.substr(3, 2).c_str())); }

string endTime12(const char* t24, int duration) {
    return minutesTo12h(atoi(string(t24).substr(0, 2).c_str()) * 60 + atoi(string(t24).substr(3, 2).c_str()) + duration);
}

string formatDuration(int m) {
    char buf[20];
    if (m < 60) snprintf(buf, sizeof(buf), "%dm", m);
    else if (m % 60 == 0) snprintf(buf, sizeof(buf), "%dh", m / 60);
    else snprintf(buf, sizeof(buf), "%dh %dm", m / 60, m % 60);
    return buf;
}

// Returns "" if the user types 0 to cancel
string readDate(const string& prompt, bool futureOnly) {
    while (true) {
        string d = readLine(prompt);
        if (d == "0") return "";
        if (!validDate(d)) { cout << "  [!] Invalid date. Use DD-MM-YYYY, e.g. 25-12-2026 (or 0 to cancel).\n"; continue; }
        if (futureOnly && dateKey(d) < dateKey(todayDate())) {
            cout << "  [!] That date is in the past. Enter again (or 0 to cancel).\n";
            continue;
        }
        return d;
    }
}

// Time for a given date; a time that has already passed is refused. Enter keeps 'keepValue'.
string readExamTime(const string& prompt, const string& date, const string& keepValue /* = "" */) {
    while (true) {
        string s = readLine(prompt), t;
        if (s.empty() && !keepValue.empty()) t = keepValue;
        else if (!parseTime(s, t)) {
            cout << "  [!] Invalid time. Use e.g. 10:00 AM, 2:30 PM or 14:30.\n";
            continue;
        }
        if (toMinutes(date, t) < nowMinutes()) { cout << "  [!] That time has already passed. Enter again.\n"; continue; }
        return t;
    }
}

int readDuration(const string& prompt, int keepValue /* = 0 */) {
    while (true) {
        string s = readLine(prompt);
        if (s.empty() && keepValue > 0) return keepValue;
        if (!s.empty() && s.size() <= 4 && s.find_first_not_of("0123456789") == string::npos) {
            int n = atoi(s.c_str());
            if (n >= 10 && n <= 600) return n;
        }
        cout << "  [!] Enter the duration in minutes, between 10 and 600 (e.g. 60, 90, 120).\n";
    }
}

string readSyllabus() {
    cout << "  Enter the syllabus. You can type or paste MANY lines (up to " << SYLLABUS_MAX - 100 << " characters).\n"
         << "  When you are finished, type END on a new line and press Enter.\n";
    while (true) {
        string all;
        while (true) {
            string line = readLine("  > ");
            if (upper(line) == "END") break;
            if (!all.empty()) all += "\n";
            all += line;
        }
        if (all.find_first_not_of(" \n") == string::npos) {
            cout << "  [!] Syllabus cannot be empty. Enter again.\n";
            continue;
        }
        if ((int)all.size() > SYLLABUS_MAX - 100) {
            all.resize(SYLLABUS_MAX - 100);
            cout << "  [!] Syllabus was too long and has been shortened to fit.\n";
        }
        return all;
    }
}

// ---------------------- File handling ------------------------
vector<ExamNotice> loadExams() {
    vector<ExamNotice> v;
    ifstream in(EXAM_FILE, ios::binary);
    ExamNotice e;
    while (in.read((char*)&e, sizeof(e))) v.push_back(e);
    return v;
}

void saveExams(const vector<ExamNotice>& v) {
    ofstream out(EXAM_FILE, ios::binary | ios::trunc);
    for (size_t i = 0; i < v.size(); i++) out.write((const char*)&v[i], sizeof(ExamNotice));
    out.flush();   // written to disk instantly
}

void appendExam(const ExamNotice& e) {
    ofstream out(EXAM_FILE, ios::binary | ios::app);
    out.write((const char*)&e, sizeof(e));
    out.flush();   // routine is updated instantly
}

vector<TeacherAccount> loadTeachers() {
    vector<TeacherAccount> v; ifstream in(TEACHER_FILE, ios::binary); TeacherAccount t;
    while (in.read((char*)&t, sizeof(t))) v.push_back(t);
    return v;
}

void saveTeachers(const vector<TeacherAccount>& v) {
    ofstream out(TEACHER_FILE, ios::binary | ios::trunc);
    for (size_t i = 0; i < v.size(); i++) out.write((const char*)&v[i], sizeof(TeacherAccount));
}

vector<StudentAccount> loadStudents() {
    vector<StudentAccount> v; ifstream in(STUDENT_FILE, ios::binary); StudentAccount s;
    while (in.read((char*)&s, sizeof(s))) v.push_back(s);
    return v;
}

void saveStudents(const vector<StudentAccount>& v) {
    ofstream out(STUDENT_FILE, ios::binary | ios::trunc);
    for (size_t i = 0; i < v.size(); i++) out.write((const char*)&v[i], sizeof(StudentAccount));
}

// exams.dat from an older version has a different record size: keep it safe under another name
void checkExamFileVersion() {
    ifstream in(EXAM_FILE, ios::binary | ios::ate);
    if (!in) return;
    size_t sz = (size_t)in.tellg();
    in.close();
    if (sz % sizeof(ExamNotice) != 0) {
        rename(EXAM_FILE, "exams_old_version.dat");
        cout << "\n  [i] Found an exams.dat from an older version. It was renamed to exams_old_version.dat\n"
             << "      and a fresh exam file will be used.\n";
    }
}

void sendSimulatedSMS(const char* message) {
    ofstream log(SMS_FILE, ios::app);
    log << "[" << todayDate() << "] " << message << "\n";
    cout << "\n  📱 [SMS SENT] " << message << "\n";
}

bool sameBatch(const ExamNotice& e, const string& dept, int batch, char sec) {
    return upper(e.dept) == upper(dept) && e.batch == batch && toupper(e.section) == toupper(sec);
}

long long startMin(const ExamNotice& e) { return toMinutes(e.date, e.examTime); }

long long endMin(const ExamNotice& e)   { return startMin(e) + e.duration; }

// An exam is PAST when its end time has passed. Past exams leave the routine but stay in exams.dat.
bool isPast(const ExamNotice& e) { return endMin(e) <= nowMinutes(); }

bool examLess(const ExamNotice& a, const ExamNotice& b) { return startMin(a) < startMin(b); }

string statusText(const ExamNotice& e) {
    if (e.status == 1) return "CANCELLED";
    if (isPast(e)) return "COMPLETED";
    if (e.status == 2) return "POSTPONED";
    return "SCHEDULED";
}

int pickExam(const string& prompt, const vector<ExamNotice>& list) {
    while (true) {
        int id = readInt(prompt);
        if (id == 0) return 0;
        for (size_t i = 0; i < list.size(); i++)
            if (list[i].examID == id) return id;
        cout << "  [!] That ID is not in the list above. Enter again.\n";
    }
}

int findExam(const vector<ExamNotice>& all, int id) {
    for (size_t i = 0; i < all.size(); i++) if (all[i].examID == id) return (int)i;
    return -1;
}
