PLACEMENT BOARD - FINAL PRESENTATION UPDATE
===========================================

This is the final prepared update of the C++ console-based Placement Board
academic project. It retains the existing .cpp file structure and text-file
storage. No additional application header files have been introduced.

PROJECT FILES
-------------
main.cpp          Program entry point and main menu
user.cpp          Base User class and masked password helper
student.cpp       Student module
company.cpp       Company module
admin.cpp         Admin module and reports
drive.cpp         Placement drive management
application.cpp   Application and status management
data/             Text files used for persistent records
FINAL_PRESENTATION_GUIDE.txt  Demo flow, sample credentials and viva notes

FEATURES / SAFEGUARDS IN THIS FINAL UPDATE
------------------------------------------
- Existing Admin, Student and Company workflows retained.
- Duplicate student/company ID and email checks when adding records.
- Student CGPA and backlog validation when adding records.
- Placement drive ID and eligibility-criteria validation.
- Duplicate student application prevention.
- Company status updates restricted to applications for its own drives.
- Admin placement drive viewing and deletion.
- Deleting a drive also removes its linked applications.
- Student deletion is blocked while the student has application history.
- Company deletion is blocked while the company has placement drives.
- Student/company deletion and application-status updates use temporary and
  backup files to reduce the risk of losing the original data on save failure.
- Admin report counts unique accepted student IDs.

IMPORTANT LIMITATIONS
---------------------
- Passwords are stored as plain text in the sample text files. This is not
  suitable for a real production system.
- The application uses console input and conio.h/_getch() for password entry.
- Some older update/menu paths still use direct numeric input; enter valid
  numeric values during the demonstration.
- This is an academic project, not a production-ready placement platform.

BUILD (WINDOWS)
--------------
Use MinGW-w64 or MSVC with conio.h support. Keep the data folder alongside
PlacementBoard.exe and run the program with the project folder as its working
 directory.

Example:
    g++ -std=c++11 main.cpp -o PlacementBoard.exe
    PlacementBoard.exe

Compile main.cpp only. The other .cpp files are included by the existing
project structure; compiling all files separately may cause duplicate symbols.

DATA BACKUP
-----------
Make a copy of the complete data folder before testing record updates or
record deletions. The included data files contain sample demonstration data.
See FINAL_PRESENTATION_GUIDE.txt for demo sequence, sample logins and viva
preparation.
