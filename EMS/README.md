# Employee Management System (EMS)

A simple and practical **Employee Management System** project with:

- `ems.cpp` as the C++ backend workflow (OOP + menu-driven system)
- `index.html` as the smart dashboard UI concept

## Features

### C++ Backend (`ems.cpp`)

- OOP design using `Employee` and `EmployeeManagementSystem` classes
- Employee details:
  - Employee ID
  - Name
  - Role
  - Department
  - Phone number
  - Email ID
  - Address
  - Account number
  - Working hours
  - Hourly rate
  - Entry time
  - Exit time
  - Attendance status
  - Mood
- Add, view, search, update, delete employees
- Search by employee ID and name keyword
- Attendance marking
- Dashboard summary (present/late/remote/leave)
- Sorting:
  - by name
  - by working hours
- Payroll estimate (daily)
- CSV report export (`employees_report.csv`)
- Data persistence (`employees_data.txt`)
- Role-based mode:
  - HR / Manager can modify records
  - Employee has read-focused access

### Frontend UI (`index.html`)

- Smart dashboard cards
- Role-based UI behavior
- Employee card search + attendance filter
- Quick add employee form
- Remove employee action
- Attendance calendar
- Drag-and-drop Kanban tasks
- Task completion progress bar
- Real-time notifications panel
- Mood tracker
- Chatbot-like quick help box
- Theme toggle (light/dark)
- Local storage persistence (employees, theme, mood)

## Project Structure

```text
D:\EMS
|- ems.cpp
|- ems.exe
|- index.html
|- README.md
```

## How To Run

## 1) Compile C++ backend

From `D:\EMS`:

```powershell
g++ ems.cpp -std=c++17 -Wall -Wextra -pedantic -o ems.exe
```

## 2) Run backend

```powershell
.\ems.exe
```

## 3) Run frontend

Open `index.html` in your browser.

## Backend Menu Workflow

1. Login as role (`HR`, `Manager`, or `Employee`)
2. Add employees with complete details
3. Mark attendance and update entry/exit
4. Search, sort, and update records
5. Check dashboard and payroll estimate
6. Export CSV report when needed

## Files Generated During Use

- `employees_data.txt` -> saved backend records
- `employees_report.csv` -> exported report

## Notes

- Backend and frontend are currently separate workflows.
- Frontend data is stored in browser localStorage.
- Backend data is stored in project files.
- You can later connect both using an API layer.
