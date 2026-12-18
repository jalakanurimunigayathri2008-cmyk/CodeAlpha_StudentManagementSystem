# Smart Student Management System

A beginner-friendly, menu-driven C console application for managing students and college operations. It uses standard C libraries, binary files for permanent record storage, modular source files, and role-based menus.

## Features

- Student CRUD, duplicate roll prevention, active/inactive/transferred status
- Section assignment, transfer, and section counts
- Date-wise attendance, duplicate prevention, corrections, daily/monthly reports
- Marks, grading, pass/fail, subject averages, toppers, and improvement reports
- Assignments, submission status, overdue reports
- Partial fee payments, receipts, payment history, pending fees
- Timetable entry and section/room/faculty clash detection
- Leave, bonafide, ID card, and complaint requests
- Admin, faculty, student, and CR login permissions
- Attendance, fee, assignment, and request notifications
- Reports, activity logs, backups, and recovery

## Build and Run on Windows

Open this folder in VS Code and run:

```powershell
cd SmartStudentManagementSystem
gcc -std=c11 -Wall -Wextra -pedantic main.c common.c authentication.c file_management.c student.c section.c attendance.c examination.c assignment.c fees.c timetable.c requests.c notifications.c reports.c -o smart_student.exe
.\smart_student.exe
```

With PowerShell, you can also compile all C source files:

```powershell
gcc -std=c11 -Wall -Wextra -pedantic *.c -o smart_student.exe
.\smart_student.exe
```

## Default Login

- Admin: `admin` / `admin123`
- Faculty: `faculty` / `faculty123`
- Student: `student` / `student123`
- CR: `cr` / `cr123`

The system creates `data/` files after startup or on first save.

## Data Files

Binary records are stored in `data/*.dat`. Activity is written to `data/activity.log`. Backups are created as timestamped directories under `backups/`.

## Main Menu

After login, the menu exposes only supported role operations:

- Admin: full access
- Faculty: student academic, attendance, assignment, marks, requests, timetable
- Student: personal records and request submission
- CR: section and authorized request operations
