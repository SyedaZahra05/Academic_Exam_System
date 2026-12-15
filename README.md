# Academic Exam Routine Management System

**Metropolitan University · Department of CSE · Batch 64 · Section B** 

A modular **C++11 console application** for managing university exam routines. It uses file-based storage, checks for batch and room conflicts, and publishes results. Four modules (Teacher, Student, Exam, Result) share the same examination records.

---

## Why this project?

This project started after we had a disagreement with our classmates about exam dates and times. We wanted one place where the routine is saved, checked for clashes, and shown to everyone, so nobody has to argue about it again.
A small scheduling mistake can affect an entire batch. This system addresses four common problems:

| Problem                   | How the system helps                                          |
| ------------------------- | ------------------------------------------------------------- |
| Date clashes              | Warns when a batch already has an exam on the same date       |
| Room overlap              | Warns when a room is already in use at an overlapping time    |
| Scattered information     | Students see their routine and syllabus in one place          |
| Delayed result visibility | Result status (Published / Not Published) is tracked per exam |

---

## Features

### Teacher module

- Registration protected by a **teacher secret code**
- Duplicate teacher ID check
- Login, password change and password recovery
- Dashboard with course info and batch (department / batch / section) filtering
- Book, edit, postpone and cancel exams, upload results, view exam history

### Student module

- Registration with student ID, name, department, batch and section
- Duplicate student ID check
- Login, password change and password recovery
- Personalized routine filtered by department, batch and section
- View syllabus, exam history and result status

### Exam module

- Booking flow: group, date, time, duration, room, title, marks, syllabus
- **Batch conflict check:** same department, batch, section and date
- **Room conflict check:** same room with overlapping time (`existing_start < proposed_end AND proposed_start < existing_end`)
- Conflicts show a warning and ask for confirmation (Y/N), so the teacher stays in control
- Cancelled exams are ignored in conflict checks

### Result module

- Attach a result PDF path to an exam
- Toggle publication status
- Writes a **simulated SMS alert** to `sms_log.txt`
- History view with three states: *Published*, *Not Published*, *Cancelled*
- Note: the PDF itself is not uploaded or opened, only its path is stored

---

## Project structure
```
Academic_Exam_System/
├── main.cpp          # Main menu
├── Makefile          # Builds all modules into one executable
├── common.h / .cpp   # Shared structs, validation, date/time helpers, file I/O, SMS log
├── Teacher/          # teacher.h, login, registration, password, dashboard, batch selection
├── Student/          # student.h, login, registration, password, dashboard, exam view
├── Exam/             # exam.h, booking, conflict, routine display, edit, postpone, cancel
├── Result/           # result.h, upload, publish, status, view, history
├── README.md
└── .gitignore

```

### Data files (created at runtime)

| File           | Contents                                                            |
| -------------- | ------------------------------------------------------------------- |
| `teachers.dat` | Teacher accounts                                                    |
| `students.dat` | Student accounts                                                    |
| `exams.dat`    | Exam notices (schedule, room, marks, syllabus, status, result path) |
| `sms_log.txt`  | Simulated result-publication alerts                                 |

---

## Requirements

- A C++11 compatible compiler (e.g. `g++`)
- `make`
- Windows, Linux or macOS terminal

---

## Build and run
```bash
# 1. Clone the repository
git clone https://github.com/SyedaZahra05/Academic_Exam_System.git
cd Academic_Exam_System

# 2. Build
make

# 3. Run (replace with your executable name from the Makefile)
./exam_system

```

> On Windows (MinGW), run `mingw32-make` and then `exam_system.exe`.

---

## How to use

1. Start the program and choose **Teacher** or **Student** from the main menu.
2. **Register** a new account (teachers need the secret code), then **log in**.
3. Teacher: book an exam, then upload its result when ready.
4. Student: view the routine, syllabus and result status.

### Example workflow

`Teacher logs in` → `Exam is booked and conflicts are checked` → `Student views routine` → `Teacher publishes result path` → `Student checks status`

---

## Team Members

| Module | Name | GitHub Profile |
|---|---|---|
| Teacher | Syeda Zahra Nusrat | [@SyedaZahra05](https://github.com/SyedaZahra05) |
| Student | Sadia Payel | [@sadiapayel708-cpu](https://github.com/sadiapayel708-cpu) |
| Exam | Sayma Akter Niyoti | [@niyoti-niyoti](https://github.com/niyoti-niyoti) |
| Result | Rahnuma Zaman Chowdhury Niha | [@rahnumazamanchowdhuryniha-tech](https://github.com/rahnumazamanchowdhuryniha-tech) |

## Limitations and future work

**Current limitations**

- Passwords are stored as plain text
- SMS alerts are simulated (written to a log file)
- PDFs are referenced by path only

**Planned improvements**

- Hash passwords and add stronger access control
- Validate and back up stored data
- Open and host actual result PDFs; real email/SMS
- Database-backed storage
- GUI or web/mobile client
- Admin analytics dashboard and automated reports

---

