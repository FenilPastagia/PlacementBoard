#pragma once
#include "user.cpp"
#include "company.cpp"
#include "student.cpp"
#include "drive.cpp"
#include "application.cpp"
#include <vector>

// DERIVED CLASS: Admin inherits from User
class admin : public User {
    private:
        string username;

    public:
        bool login() override {
            string user, pass;
            
            cout << "========================================" << endl;
            cout << "              ADMIN LOGIN               " << endl;
            cout << "========================================" << endl;
            
            cout << "Enter Username: ";
            cin >> user;
            
            cout << "Enter Password: ";
            pass = getMaskedPassword();

            ifstream file("data/admin.txt");
            if (!file) {
                cout << "\nError: data/admin.txt file not found!" << endl;
                return false;
            }

            string fileUser, filePass;
            while (file >> fileUser >> filePass) {
                if (user == fileUser && pass == filePass) {
                    file.close();
                    cout << "\nLogin Successful!" << endl;
                    return true;
                }
            }

            file.close();
            cout << "\nInvalid Username or Password!" << endl;
            return false;
        }

        void studentManagement() {
            int choice, targetId;
            student s;
            do {
                cout << "\n========================================" << endl;
                cout << "          STUDENT MANAGEMENT            " << endl;
                cout << "========================================" << endl;
                cout << "1. Add Student" << endl;
                cout << "2. View All Students" << endl;
                cout << "3. Update Student" << endl;
                cout << "4. Delete Student" << endl;
                cout << "5. Back" << endl;
                cout << "Enter choice: ";
                cin >> choice;
                switch (choice) {
                    case 1:
                        s.getStudentData();
                        s.saveToFile();
                        break;
                    case 2:
                        s.viewAllStudents();
                        break;
                    case 3:
                        cout << "Enter Student ID to Update: ";
                        cin >> targetId;
                        s.updateStudent(targetId);
                        break;
                    case 4:
                        cout << "Enter Student ID to Delete: ";
                        cin >> targetId;
                        s.deleteStudent(targetId);
                        break;
                    case 5:
                        break;
                    default:
                        cout << "\nInvalid Choice! Try again." << endl;
                }
            } while (choice != 5);
        }

        void companyManagement() {
            int choice, targetId;
            company c;
            do {
                cout << "\n========================================" << endl;
                cout << "          COMPANY MANAGEMENT            " << endl;
                cout << "========================================" << endl;
                cout << "1. Add Company" << endl;
                cout << "2. View All Companies" << endl;
                cout << "3. Update Company" << endl;
                cout << "4. Delete Company" << endl;
                cout << "5. Back" << endl;
                cout << "Enter choice: ";
                cin >> choice;
                switch (choice) {
                    case 1:
                        c.getCompanyData();
                        c.saveToFile();
                        break;
                    case 2:
                        c.viewAllCompanies();
                        break;
                    case 3:
                        cout << "Enter Company ID to Update: ";
                        cin >> targetId;
                        c.updateCompany(targetId);
                        break;
                    case 4:
                        cout << "Enter Company ID to Delete: ";
                        cin >> targetId;
                        c.deleteCompany(targetId);
                        break;
                    case 5:
                        break;
                    default:
                        cout << "\nInvalid Choice! Try again." << endl;
                }
            } while (choice != 5);
        }

        void driveManagement() {
            int choice;
            do {
                cout << "\n========================================" << endl;
                cout << "       PLACEMENT DRIVE MANAGEMENT      " << endl;
                cout << "========================================" << endl;
                cout << "1. View All Placement Drives" << endl;
                cout << "2. Delete Placement Drive" << endl;
                cout << "3. Back" << endl;
                cout << "Enter choice: ";
                cin >> choice;

                switch (choice) {
                    case 1:
                        PlacementDrive::viewAllDrives();
                        break;
                    case 2: {
                        int driveId;
                        char confirm;
                        cout << "Enter Drive ID to Delete: ";
                        cin >> driveId;
                        if (driveId <= 0) {
                            cout << "\nPlease enter a valid positive Drive ID." << endl;
                            break;
                        }
                        cout << "Deleting this drive will also remove its related applications. Continue? (Y/N): ";
                        cin >> confirm;
                        if (confirm == 'Y' || confirm == 'y') {
                            PlacementDrive::deleteDrive(driveId);
                        } else {
                            cout << "\nDelete operation cancelled." << endl;
                        }
                        break;
                    }
                    case 3:
                        break;
                    default:
                        cout << "\nInvalid Choice! Try again." << endl;
                }
            } while (choice != 3);
        }

        void generateReports() {
            int totalStudents = 0, totalCompanies = 0, totalDrives = 0, totalApps = 0;
            vector<int> selectedStudentIds;
            
            ifstream fStud("data/student.txt");
            if (fStud) {
                int id, b; float c; string n, e, crs, p;
                while (fStud >> id >> n >> e >> crs >> c >> b >> p) totalStudents++;
                fStud.close();
            }
            ifstream fComp("data/company.txt");
            if (fComp) {
                int id; string n, i, l, e, p;
                while (fComp >> id >> n >> i >> l >> e >> p) totalCompanies++;
                fComp.close();
            }
            ifstream fDrive("data/drives.txt");
            if (fDrive) {
                int dId, cId, mBack; float mCgpa; string cName, jTitle, ctc;
                while (fDrive >> dId >> cId >> cName >> jTitle >> mCgpa >> mBack >> ctc) totalDrives++;
                fDrive.close();
            }
            ifstream fApp("data/applications.txt");
            if (fApp) {
                int aId, sId, dId; string sName, cName, status;
                while (fApp >> aId >> sId >> sName >> dId >> cName >> status) {
                    totalApps++;
                    if (status == "Accepted") {
                        bool alreadyCounted = false;
                        for (size_t i = 0; i < selectedStudentIds.size(); i++) {
                            if (selectedStudentIds[i] == sId) {
                                alreadyCounted = true;
                                break;
                            }
                        }
                        if (!alreadyCounted) selectedStudentIds.push_back(sId);
                    }
                }
                fApp.close();
            }

            cout << "\n========================================" << endl;
            cout << "      PLACEMENT RECRUITMENT REPORT      " << endl;
            cout << "========================================" << endl;
            cout << "Total Registered Students:  " << totalStudents << endl;
            cout << "Total Registered Companies: " << totalCompanies << endl;
            cout << "Total Active Drives:        " << totalDrives << endl;
            cout << "Total Student Applications: " << totalApps << endl;
            cout << "Total Students Selected:    " << selectedStudentIds.size() << endl;
            cout << "========================================" << endl;
        }

        void searchModule() {
            int searchChoice;
            cout << "\n========================================" << endl;
            cout << "             SEARCH MODULE              " << endl;
            cout << "========================================" << endl;
            cout << "1. Search Student by ID" << endl;
            cout << "2. Search Company by ID" << endl;
            cout << "Enter choice: ";
            cin >> searchChoice;

            if (searchChoice == 1) {
                int targetId;
                cout << "Enter Student ID to Search: ";
                cin >> targetId;
                
                ifstream file("data/student.txt");
                if (!file) { 
                    cout << "\nNo student records!" << endl; 
                    return; 
                }
                int id, backlogs; float cgpa; string name, email, course, pass;
                bool found = false;
                while (file >> id >> name >> email >> course >> cgpa >> backlogs >> pass) {
                    if (id == targetId) {
                        found = true;
                        for (size_t i = 0; i < name.length(); i++) if (name[i] == '_') name[i] = ' ';
                        cout << "\n[STUDENT FOUND]\nID: " << id << "\nName: " << name << "\nEmail: " << email << "\nCourse: " << course << "\nCGPA: " << cgpa << "\nBacklogs: " << backlogs << endl;
                        break;
                    }
                }
                file.close();
                if (!found) {
                    cout << "\nStudent record not found!" << endl;
                }
            } else if (searchChoice == 2) {
                int targetId;
                cout << "Enter Company ID to Search: ";
                cin >> targetId;
                
                ifstream file("data/company.txt");
                if (!file) { 
                    cout << "\nNo company records!" << endl; 
                    return; 
                }
                int id; string name, industry, location, email, pass;
                bool found = false;
                while (file >> id >> name >> industry >> location >> email >> pass) {
                    if (id == targetId) {
                        found = true;
                        for (size_t i = 0; i < name.length(); i++) if (name[i] == '_') name[i] = ' ';
                        for (size_t i = 0; i < industry.length(); i++) if (industry[i] == '_') industry[i] = ' ';
                        for (size_t i = 0; i < location.length(); i++) if (location[i] == '_') location[i] = ' ';
                        cout << "\n[COMPANY FOUND]\nID: " << id << "\nName: " << name << "\nIndustry: " << industry << "\nLocation: " << location << "\nEmail: " << email << endl;
                        break;
                    }
                }
                file.close();
                if (!found) {
                    cout << "\nCompany record not found!" << endl;
                }
            } else {
                cout << "\nInvalid search choice!" << endl;
            }
        }

        void showDashboard() {
            int choice;
            do {
                cout << "\n========================================" << endl;
                cout << "            ADMIN DASHBOARD             " << endl;
                cout << "========================================" << endl;
                cout << "1. Student Management" << endl;
                cout << "2. Company Management" << endl;
                cout << "3. Placement Drive Management" << endl;
                cout << "4. Application Management" << endl;
                cout << "5. Selection Management" << endl;
                cout << "6. Reports" << endl;
                cout << "7. Search" << endl;
                cout << "8. Logout" << endl;
                cout << "Enter choice: ";
                cin >> choice;

                switch (choice) {
                    case 1:
                        studentManagement();
                        break;
                    case 2:
                        companyManagement();
                        break;
                    case 3:
                        driveManagement();
                        break;
                    case 4:
                        Application::viewCompanyApplications(-1);
                        break;
                    case 5:
                        Application::viewCompanyApplications(-1);
                        Application::updateStatus();
                        break;
                    case 6:
                        generateReports();
                        break;
                    case 7:
                        searchModule();
                        break;
                    case 8:
                        cout << "\nLogging out..." << endl;
                        break;
                    default:
                        cout << "\nInvalid Choice! Try again." << endl;
                }
            } while (choice != 8);
        }
};