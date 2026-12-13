#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>

using namespace std;

class PlacementDrive {
    private:
        int driveId;
        int companyId;
        string companyName;
        string jobTitle;
        float minCgpa;
        int maxBacklogs;
        string packageCTC;

    public:
        int getDriveId() { 
            return driveId; 
        }
        
        int getCompanyId() { 
            return companyId; 
        }
        
        string getCompanyName() { 
            return companyName; 
        }
        
        string getJobTitle() { 
            return jobTitle; 
        }
        
        float getMinCgpa() { 
            return minCgpa; 
        }
        
        int getMaxBacklogs() { 
            return maxBacklogs; 
        }

        void createDrive(int cId, string cName) {
            companyId = cId;
            companyName = cName;
            for (int i = 0; i < companyName.length(); i++) {
                if (companyName[i] == ' ') companyName[i] = '_';
            }

            cout << "\n========================================" << endl;
            cout << "         CREATE PLACEMENT DRIVE         " << endl;
            cout << "========================================" << endl;

            cout << "Enter Drive ID: ";
            cin >> driveId;
            
            cout << "Enter Job Title: ";
            cin >> ws;
            getline(cin, jobTitle);
            for (int i = 0; i < jobTitle.length(); i++) {
                if (jobTitle[i] == ' ') jobTitle[i] = '_';
            }
            
            cout << "Enter Minimum CGPA Required: ";
            cin >> minCgpa;
            
            cout << "Enter Maximum Allowed Backlogs: ";
            cin >> maxBacklogs;
            
            cout << "Enter Package/CTC (e.g. 6_LPA): ";
            cin >> packageCTC;

            if (driveId <= 0 || minCgpa < 0.0f || minCgpa > 10.0f || maxBacklogs < 0 || packageCTC.empty()) {
                cout << "\nInvalid drive details. Use a positive Drive ID, CGPA from 0 to 10 and non-negative backlogs." << endl;
                return;
            }
            ifstream checkFile("data/drives.txt");
            int existingDriveId, existingCompanyId, existingBacklogs;
            float existingCgpa;
            string existingCompany, existingTitle, existingCTC;
            while (checkFile >> existingDriveId >> existingCompanyId >> existingCompany >> existingTitle >> existingCgpa >> existingBacklogs >> existingCTC) {
                if (existingDriveId == driveId) {
                    cout << "\nThis Drive ID already exists. Please use a unique Drive ID." << endl;
                    checkFile.close();
                    return;
                }
            }
            checkFile.close();
            ofstream file("data/drives.txt", ios::app);
            if (!file) {
                cout << "\nError saving to data/drives.txt!" << endl;
                return;
            }
            file << driveId << " " << companyId << " " << companyName << " " << jobTitle << " " << minCgpa << " " << maxBacklogs << " " << packageCTC << "\n";
            file.close();
            cout << "\nPlacement Drive Created Successfully!" << endl;
        }

        static void viewAllDrives() {
            ifstream file("data/drives.txt");
            if (!file) {
                cout << "\nNo placement drive records found!" << endl;
                return;
            }
            int dId, cId, mBack;
            float mCgpa;
            string cName, jTitle, ctc;

            cout << "\n==========================================================================================" << endl;
            cout << "Drive ID\tCompany Name\t\tJob Title\t\tMin CGPA\tMax Backlogs\tCTC" << endl;
            cout << "==========================================================================================" << endl;
            
            while (file >> dId >> cId >> cName >> jTitle >> mCgpa >> mBack >> ctc) {
                string dispCName = cName;
                string dispTitle = jTitle;
                for (size_t i = 0; i < dispCName.length(); i++) if (dispCName[i] == '_') dispCName[i] = ' ';
                for (size_t i = 0; i < dispTitle.length(); i++) if (dispTitle[i] == '_') dispTitle[i] = ' ';

                cout << dId << "\t\t" << dispCName << "\t\t" << dispTitle << "\t\t" << mCgpa << "\t\t" << mBack << "\t\t" << ctc << endl;
            }
            file.close();
            cout << "==========================================================================================" << endl;
        }


        static bool deleteDrive(int targetDriveId) {
            ifstream source("data/drives.txt");
            if (!source) {
                cout << "\nError: data/drives.txt file not found!" << endl;
                return false;
            }

            ofstream temp("data/drives_temp.txt");
            if (!temp) {
                cout << "\nUnable to create temporary drive file!" << endl;
                source.close();
                return false;
            }

            int dId, cId, maxBacklogs;
            float minCgpa;
            string cName, title, ctc;
            bool found = false;

            while (source >> dId >> cId >> cName >> title >> minCgpa >> maxBacklogs >> ctc) {
                if (dId == targetDriveId) {
                    found = true;
                } else {
                    temp << dId << " " << cId << " " << cName << " " << title << " "
                         << minCgpa << " " << maxBacklogs << " " << ctc << "\n";
                }
            }
            source.close();
            temp.close();

            if (!found) {
                remove("data/drives_temp.txt");
                cout << "\nPlacement drive with ID " << targetDriveId << " was not found." << endl;
                return false;
            }

            // Rename through a backup so this also works on Windows, where
            // rename() does not replace an existing destination file.
            remove("data/drives_backup.txt");
            if (rename("data/drives.txt", "data/drives_backup.txt") != 0) {
                cout << "\nCould not prepare the drive file for updating." << endl;
                remove("data/drives_temp.txt");
                return false;
            }
            if (rename("data/drives_temp.txt", "data/drives.txt") != 0) {
                rename("data/drives_backup.txt", "data/drives.txt");
                cout << "\nCould not save the drive changes. Original file has been restored." << endl;
                remove("data/drives_temp.txt");
                return false;
            }
            remove("data/drives_backup.txt");

            // Remove applications linked to the deleted drive to avoid orphan records.
            ifstream appSource("data/applications.txt");
            if (appSource) {
                ofstream appTemp("data/applications_temp.txt");
                if (!appTemp) {
                    cout << "\nWarning: Drive deleted, but related applications could not be cleaned up." << endl;
                    appSource.close();
                    return true;
                }

                int appId, studentId, driveId;
                string studentName, companyName, status;
                int removedApplications = 0;
                while (appSource >> appId >> studentId >> studentName >> driveId >> companyName >> status) {
                    if (driveId == targetDriveId) {
                        removedApplications++;
                    } else {
                        appTemp << appId << " " << studentId << " " << studentName << " "
                                << driveId << " " << companyName << " " << status << "\n";
                    }
                }
                appSource.close();
                appTemp.close();

                remove("data/applications_backup.txt");
                if (rename("data/applications.txt", "data/applications_backup.txt") != 0) {
                    cout << "\nWarning: Drive deleted, but related applications could not be updated." << endl;
                    remove("data/applications_temp.txt");
                } else if (rename("data/applications_temp.txt", "data/applications.txt") != 0) {
                    rename("data/applications_backup.txt", "data/applications.txt");
                    cout << "\nWarning: Drive deleted, but application records were restored because cleanup failed." << endl;
                    remove("data/applications_temp.txt");
                } else {
                    remove("data/applications_backup.txt");
                    cout << "Related applications removed: " << removedApplications << endl;
                }
            }

            cout << "\nPlacement drive deleted successfully!" << endl;
            return true;
        }

        static bool getDriveDetails(int targetDriveId, int &cId, string &cName, float &reqCgpa, int &maxBack) {
            ifstream file("data/drives.txt");
            if (!file) return false;
            int dId, mBack;
            float mCgpa;
            string compName, jTitle, ctc;
            while (file >> dId >> cId >> compName >> jTitle >> mCgpa >> mBack >> ctc) {
                if (dId == targetDriveId) {
                    cName = compName;
                    reqCgpa = mCgpa;
                    maxBack = mBack;
                    file.close();
                    return true;
                }
            }
            file.close();
            return false;
        }
};