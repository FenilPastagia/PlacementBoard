# Placement Board

Placement Board is a console-based college placement management system developed in C++ as part of our MCA Semester 1 project. The main purpose of this project is to simplify campus recruitment activities by managing students, companies, placement drives and applications in one place.

The project uses object-oriented programming and file handling without requiring an external database.

## Features

### Admin
- Add, view, update and delete student and company records.
- View and delete placement drives.
- View student applications and accept or reject applicants.
- Search students and companies by ID.
- Generate recruitment summary reports with unique selected student counts.

### Student
- Log in and view academic profile.
- Browse available placement drives.
- Apply for drives based on CGPA and backlog eligibility.
- Track application status (Pending, Accepted or Rejected).

### Company
- Log in and view company profile.
- Create placement drives with eligibility criteria and CTC.
- View applications for its own placement drives.
- Accept or reject applicants for its own drives.

### Validation and Data Handling
- Masked password input.
- Duplicate student and company ID and email checks during registration.
- Duplicate drive ID and application prevention.
- Restrictions on deleting students with application history and companies with active drives.
- Cleanup of related applications when a placement drive is deleted.
- Persistent text-file storage with temporary and backup files for selected update operations.

## Technologies Used

- C++ (C++11)
- Object-Oriented Programming: inheritance, encapsulation, abstraction and polymorphism
- File handling using `ifstream` and `ofstream`
- Windows console input using `conio.h` and `_getch()`

## Project Structure

```text
PlacementBoard/
├── main.cpp          # Entry point and role selection
├── user.cpp          # Base class and password masking
├── admin.cpp         # Admin module and reports
├── student.cpp       # Student module
├── company.cpp       # Company module
├── drive.cpp         # Placement drive management
├── application.cpp   # Application and selection management
├── data/
│   ├── admin.txt
│   ├── student.txt
│   ├── company.txt
│   ├── drives.txt
│   └── applications.txt
└── README.md
```

## How to Run

### Requirements

- Windows operating system
- MinGW-w64 (G++) or a compatible C++ compiler with `conio.h` support

### Compilation and Execution

1. Clone or download the repository.
2. Open a terminal in the project directory.
3. Compile the project:

   ```bash
   g++ -std=c++11 main.cpp -o PlacementBoard.exe
   ```

4. Run the application in Windows PowerShell:

   ```powershell
   .\PlacementBoard.exe
   ```

5. Select Admin, Student or Company login from the main menu.

Compile only `main.cpp`, as the other source files are included through the existing project structure. Keep the `data` folder in the project directory and run the application from that directory.

## Current Limitations

This project is intended for academic use. It uses a console interface and text files for storage. Passwords are masked during input but stored in plain text. Some menu options require valid numeric input. The system is not designed for concurrent users or production deployment.

## Future Enhancements

- Graphical user interface or web-based interface
- Database integration
- Secure password hashing
- Improved input validation
- Placement notifications and advanced recruitment reports

## Team Members

| Name | Enrollment No. |
| --- | --- |
| Fenil Pastagia | ET26MTCA029 |
| Vrunda Trivedi | ET26MTCA062 |
| Ami Unadkat | ET26MTCA063 |

**Project Guide:** Prof. Bhumika Patel

**Institute:** Sarvajanik College of Engineering and Technology (SCET), Surat  
**Course:** MCA, Semester 1  
**Academic Year:** 2026–27

## Acknowledgement

We would like to thank our project guide for her guidance and support throughout the development of this project. We also appreciate the efforts and cooperation of all our team members in completing Placement Board.
