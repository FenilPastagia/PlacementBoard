#pragma once
#include "user.cpp"
#include "drive.cpp"
#include "application.cpp"

// DERIVED CLASS: Student inherits from User
class student : public User {
    private:
        int id;
        string name;
        string course;
        float cgpa;
        int backlogs;

    public:
        void getStudentData() {
            cout << "\n========================================" << endl;
            cout << "              ADD STUDENT               " << endl;
            cout << "========================================" << endl;
            
            cout << "Enter Student ID: ";
            cin >> id;
            
            cout << "Enter Full Name: ";
            cin >> ws;
            getline(cin, name);
            
            for (int i = 0; i < name.length(); i++) {
                if (name[i] == ' ') {
                    name[i] = '_';
                }
            }

            cout << "Enter Email: ";
            cin >> email;
            
            cout << "Enter Course (e.g. MCA/BCA): ";
            cin >> course;
            
            cout << "Enter CGPA: ";
            cin >> cgpa;
            
            cout << "Enter Active Backlogs: ";
            cin >> backlogs;
            
            cout << "Set Password for Student: ";
            password = getMaskedPassword();
        }

        void displayStudentData() {
            string displayName = name;
            for (int i = 0; i < displayName.length(); i++) {
                if (displayName[i] == '_') {
                    displayName[i] = ' ';
                }
            }
            cout << id << "\t" << displayName << "\t\t" << email << "\t" << course << "\t" << cgpa << "\t" << backlogs << endl;
        }

        void saveToFile() {
            if (id <= 0 || cgpa < 0.0f || cgpa > 10.0f || backlogs < 0 ||
                email.find('@') == string::npos || email.find('.') == string::npos) {
                cout << "\nInvalid student details. Check ID, email, CGPA (0-10) and backlogs." << endl;
                return;
            }
            ifstream checkFile("data/student.txt");
            int existingId, existingBacklogs; float existingCgpa;
            string existingName, existingEmail, existingCourse, existingPassword;
            while (checkFile >> existingId >> existingName >> existingEmail >> existingCourse >> existingCgpa >> existingBacklogs >> existingPassword) {
                if (existingId == id || existingEmail == email) {
                    cout << "\nA student with this ID or email already exists. Record was not saved." << endl;
                    checkFile.close();
                    return;
                }
            }
            checkFile.close();
            ofstream file("data/student.txt", ios::app);
            if (!file) {
                cout << "\nError saving to data/student.txt!" << endl;
                return;
            }
            
            file << id << " " << name << " " << email << " " << course << " " << cgpa << " " << backlogs << " " << password << "\n";
            file.close();
            cout << "\nStudent Added Successfully!" << endl;
        }

        void viewAllStudents() {
            ifstream file("data/student.txt");
            if (!file) {
                cout << "\nNo student records found!" << endl;
                return;
            }

            cout << "\n==========================================================================" << endl;
            cout << "ID\tName\t\tEmail\t\tCourse\tCGPA\tBacklogs" << endl;
            cout << "==========================================================================" << endl;

            while (file >> id >> name >> email >> course >> cgpa >> backlogs >> password) {
                displayStudentData();
            }

            file.close();
            cout << "==========================================================================" << endl;
        }

        bool login() override {
            cout << "\n========================================" << endl;
            cout << "             STUDENT LOGIN              " << endl;
            cout << "========================================" << endl;

            cout << "Enter Email: ";
            cin >> email;
            
            cout << "Enter Password: ";
            password = getMaskedPassword();

            ifstream file("data/student.txt");
            if (!file) {
                cout << "\nError: No student records exist!" << endl;
                return false;
            }

            int fId, fBacklogs;
            string fName, fEmail, fCourse, fPass;
            float fCgpa;

            while (file >> fId >> fName >> fEmail >> fCourse >> fCgpa >> fBacklogs >> fPass) {
                if (email == fEmail && password == fPass) {
                    file.close();
                    id = fId;
                    name = fName;
                    course = fCourse;
                    cgpa = fCgpa;
                    backlogs = fBacklogs;
                    
                    string displayName = name;
                    for (int i = 0; i < displayName.length(); i++) {
                        if (displayName[i] == '_') displayName[i] = ' ';
                    }
                    
                    cout << "\nLogin Successful! Welcome, " << displayName << endl;
                    return true;
                }
            }

            file.close();
            cout << "\nInvalid Email or Password!" << endl;
            return false;
        }

        void showDashboard() {
            int choice;

            do {
                cout << "\n========================================" << endl;
                cout << "           STUDENT DASHBOARD            " << endl;
                cout << "========================================" << endl;
                cout << "1. View My Profile" << endl;
                cout << "2. View Placement Drives" << endl;
                cout << "3. Apply for Placement" << endl;
                cout << "4. My Applications" << endl;
                cout << "5. Logout" << endl;
                cout << "Enter choice: ";
                cin >> choice;

                switch (choice) {
                    case 1: {
                        string displayName = name;
                        for (int i = 0; i < displayName.length(); i++) {
                            if (displayName[i] == '_') displayName[i] = ' ';
                        }
                        
                        cout << "\n--- MY PROFILE ---" << endl;
                        cout << "ID: " << id << endl;
                        cout << "Name: " << displayName << endl;
                        cout << "Email: " << email << endl;
                        cout << "Course: " << course << endl;
                        cout << "CGPA: " << cgpa << endl;
                        cout << "Backlogs: " << backlogs << endl;
                        break;
                    }
                    case 2:
                        PlacementDrive::viewAllDrives();
                        break;
                    case 3:
                        PlacementDrive::viewAllDrives();
                        Application::applyForDrive(id, name, cgpa, backlogs);
                        break;
                    case 4:
                        Application::viewStudentApplications(id);
                        break;
                    case 5:
                        cout << "\nLogging out..." << endl;
                        break;
                    default:
                        cout << "\nInvalid Choice! Try again." << endl;
                }
            } while (choice != 5);
        }

        void deleteStudent(int targetId) {
            // Preserve application history: a student with applications cannot be deleted.
            ifstream appFile("data/applications.txt");
            if (appFile) {
                int appId, linkedStudentId, driveId;
                string appStudentName, appCompanyName, appStatus;
                while (appFile >> appId >> linkedStudentId >> appStudentName >> driveId >> appCompanyName >> appStatus) {
                    if (linkedStudentId == targetId) {
                        appFile.close();
                        cout << "\nThis student has placement application records. Delete or archive those records first." << endl;
                        cout << "Student deletion cancelled to preserve application history." << endl;
                        return;
                    }
                }
                appFile.close();
            }

            ifstream file("data/student.txt");
            if (!file) {
                cout << "\nError: data/student.txt file not found!" << endl;
                return;
            }

            ofstream temp("data/student_temp.txt");
            if (!temp) {
                cout << "\nUnable to create temporary student file. No records were changed." << endl;
                file.close();
                return;
            }
            bool found = false;

            while (file >> id >> name >> email >> course >> cgpa >> backlogs >> password) {
                if (id == targetId) {
                    found = true;
                } else {
                    temp << id << " " << name << " " << email << " " << course << " " << cgpa << " " << backlogs << " " << password << "\n";
                }
            }

            file.close();
            temp.close();

            if (!found) {
                remove("data/student_temp.txt");
                cout << "\nStudent with ID " << targetId << " not found!" << endl;
                return;
            }
            remove("data/student_backup.txt");
            if (rename("data/student.txt", "data/student_backup.txt") != 0) {
                remove("data/student_temp.txt");
                cout << "\nUnable to prepare student file for deletion. Original data is unchanged." << endl;
                return;
            }
            if (rename("data/student_temp.txt", "data/student.txt") != 0) {
                rename("data/student_backup.txt", "data/student.txt");
                cout << "\nUnable to save student changes. Original data has been restored." << endl;
                return;
            }
            remove("data/student_backup.txt");

            if (found) {
                cout << "\nStudent record deleted successfully!" << endl;
            } else {
                cout << "\nStudent with ID " << targetId << " not found!" << endl;
            }
        }

        void updateStudent(int targetId) {
            ifstream file("data/student.txt");
            if (!file) {
                cout << "\nError: data/student.txt file not found!" << endl;
                return;
            }

            ofstream temp("data/temp.txt");
            bool found = false;

            while (file >> id >> name >> email >> course >> cgpa >> backlogs >> password) {
                if (id == targetId) {
                    found = true;
                    int choice;
                    do {
                        cout << "\n========================================" << endl;
                        cout << "          UPDATE STUDENT (" << targetId << ")         " << endl;
                        cout << "========================================" << endl;
                        cout << "1. Edit Name" << endl;
                        cout << "2. Edit Email" << endl;
                        cout << "3. Edit Course" << endl;
                        cout << "4. Edit CGPA" << endl;
                        cout << "5. Edit Backlogs" << endl;
                        cout << "6. Edit Password" << endl;
                        cout << "7. Save & Finish Updating" << endl;
                        cout << "Select field to update: ";
                        cin >> choice;

                        switch (choice) {
                            case 1:
                                cout << "Enter New Name: ";
                                cin >> ws;
                                getline(cin, name);
                                for (int i = 0; i < name.length(); i++) {
                                    if (name[i] == ' ') name[i] = '_';
                                }
                                cout << "-> Name updated!" << endl;
                                break;
                            case 2:
                                cout << "Enter New Email: ";
                                cin >> email;
                                cout << "-> Email updated!" << endl;
                                break;
                            case 3:
                                cout << "Enter New Course: ";
                                cin >> course;
                                cout << "-> Course updated!" << endl;
                                break;
                            case 4:
                                cout << "Enter New CGPA: ";
                                cin >> cgpa;
                                cout << "-> CGPA updated!" << endl;
                                break;
                            case 5:
                                cout << "Enter New Backlogs: ";
                                cin >> backlogs;
                                cout << "-> Backlogs updated!" << endl;
                                break;
                            case 6:
                                cout << "Enter New Password: ";
                                password = getMaskedPassword();
                                cout << "-> Password updated!" << endl;
                                break;
                            case 7:
                                cout << "Saving changes..." << endl;
                                break;
                            default:
                                cout << "Invalid selection! Try again." << endl;
                        }
                    } while (choice != 7);
                }
                temp << id << " " << name << " " << email << " " << course << " " << cgpa << " " << backlogs << " " << password << "\n";
            }

            file.close();
            temp.close();

            remove("data/student.txt");
            rename("data/temp.txt", "data/student.txt");

            if (found) {
                cout << "\nStudent record updated successfully!" << endl;
            } else {
                cout << "\nStudent with ID " << targetId << " not found!" << endl;
            }
        }
};