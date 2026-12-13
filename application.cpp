#pragma once
#include <iostream>
#include <string>
#include <fstream>
#include <iomanip>
#include "drive.cpp"

using namespace std;

class Application {
    private:
        int appId;
        int studentId;
        string studentName;
        int driveId;
        string companyName;
        string status; // Pending, Accepted, Rejected

    public:
        static void applyForDrive(int sId, string sName, float sCgpa, int sBacklogs) {
            int dId;
            cout << "\nEnter Drive ID to Apply: ";
            cin >> dId;

            int cId, maxBack;
            float reqCgpa;
            string cName;

            if (!PlacementDrive::getDriveDetails(dId, cId, cName, reqCgpa, maxBack)) {
                cout << "\nError: Invalid Placement Drive ID!" << endl;
                return;
            }

            // Eligibility check
            if (sCgpa < reqCgpa) {
                cout << "\nApplication Failed! Your CGPA (" << sCgpa << ") is below required (" << reqCgpa << ")." << endl;
                return;
            }
            if (sBacklogs > maxBack) {
                cout << "\nApplication Failed! Your active backlogs (" << sBacklogs << ") exceed maximum allowed (" << maxBack << ")." << endl;
                return;
            }

            // Check duplicate application
            ifstream checkFile("data/applications.txt");
            if (checkFile) {
                int existingAppId, existingSId, existingDId;
                string existingSName, existingCName, existingStatus;
                while (checkFile >> existingAppId >> existingSId >> existingSName >> existingDId >> existingCName >> existingStatus) {
                    if (existingSId == sId && existingDId == dId) {
                        cout << "\nYou have already applied for this Placement Drive!" << endl;
                        checkFile.close();
                        return;
                    }
                }
                checkFile.close();
            }

            int newAppId = 1001;
            ifstream countFile("data/applications.txt");
            if (countFile) {
                int a, b, d;
                string s1, s2, s3;
                while (countFile >> a >> b >> s1 >> d >> s2 >> s3) {
                    newAppId = a + 1;
                }
                countFile.close();
            }

            string formattedSName = sName;
            for (size_t i = 0; i < formattedSName.length(); i++) if (formattedSName[i] == ' ') formattedSName[i] = '_';

            ofstream file("data/applications.txt", ios::app);
            file << newAppId << " " << sId << " " << formattedSName << " " << dId << " " << cName << " Pending\n";
            file.close();
            cout << "\nApplication Submitted Successfully! Status: Pending" << endl;
        }

        static void viewStudentApplications(int sId) {
            ifstream file("data/applications.txt");
            if (!file) {
                cout << "\nNo application records found!" << endl;
                return;
            }
            int aId, studentId, dId;
            string sName, cName, status;

            cout << "\n==========================================================================" << endl;
            cout << "App ID\tDrive ID\tCompany Name\t\tStatus" << endl;
            cout << "==========================================================================" << endl;
            
            bool found = false;
            while (file >> aId >> studentId >> sName >> dId >> cName >> status) {
                if (studentId == sId) {
                    found = true;
                    string dispCName = cName;
                    for (size_t i = 0; i < dispCName.length(); i++) if (dispCName[i] == '_') dispCName[i] = ' ';
                    cout << aId << "\t" << dId << "\t\t" << dispCName << "\t\t" << status << endl;
                }
            }
            file.close();
            if (!found) cout << "No applications submitted yet." << endl;
            cout << "==========================================================================" << endl;
        }

        static void viewCompanyApplications(int targetCompanyId) {
            ifstream file("data/applications.txt");
            if (!file) {
                cout << "\nNo applications found!" << endl;
                return;
            }
            int aId, sId, dId;
            string sName, cName, status;

            cout << "\n==========================================================================" << endl;
            cout << "App ID\tStudent ID\tStudent Name\t\tDrive ID\tStatus" << endl;
            cout << "==========================================================================" << endl;
            
            while (file >> aId >> sId >> sName >> dId >> cName >> status) {
                int cId, mBack; float mCgpa; string compName;
                PlacementDrive::getDriveDetails(dId, cId, compName, mCgpa, mBack);
                if (cId == targetCompanyId || targetCompanyId == -1) { // -1 for Admin view all
                    string dispSName = sName;
                    for (size_t i = 0; i < dispSName.length(); i++) if (dispSName[i] == '_') dispSName[i] = ' ';
                    cout << aId << "\t" << sId << "\t\t" << dispSName << "\t\t" << dId << "\t\t" << status << endl;
                }
            }
            file.close();
            cout << "==========================================================================" << endl;
        }

        static void updateStatus(int allowedCompanyId = -1) {
            int targetAppId, choice;
            cout << "\nEnter Application ID to Update Status: ";
            cin >> targetAppId;

            cout << "Select Status:\n1. Accept (Shortlist/Select)\n2. Reject\nEnter choice: ";
            cin >> choice;
            string newStatus = (choice == 1) ? "Accepted" : (choice == 2 ? "Rejected" : "");
            if (newStatus == "") {
                cout << "\nInvalid status selected!" << endl;
                return;
            }

            ifstream file("data/applications.txt");
            if (!file) {
                cout << "\nError opening data/applications.txt!" << endl;
                return;
            }
            ofstream temp("data/temp.txt");
            int aId, sId, dId;
            string sName, cName, status;
            bool found = false;

            while (file >> aId >> sId >> sName >> dId >> cName >> status) {
                if (aId == targetAppId) {
                    int driveCompanyId, maxBacklogs;
                    float minCgpa;
                    string driveCompanyName;
                    if (!PlacementDrive::getDriveDetails(dId, driveCompanyId, driveCompanyName, minCgpa, maxBacklogs)) {
                        cout << "\nCannot update: the placement drive linked to this application was not found." << endl;
                        temp.close();
                        file.close();
                        remove("data/temp.txt");
                        return;
                    }
                    if (allowedCompanyId != -1 && driveCompanyId != allowedCompanyId) {
                        cout << "\nAccess denied! You can update applications only for your own placement drives." << endl;
                        temp.close();
                        file.close();
                        remove("data/temp.txt");
                        return;
                    }
                    found = true;
                    status = newStatus;
                }
                temp << aId << " " << sId << " " << sName << " " << dId << " " << cName << " " << status << "\n";
            }
            file.close();
            temp.close();

            if (!found) {
                remove("data/temp.txt");
                cout << "\nApplication ID not found!" << endl;
                return;
            }
            remove("data/applications_backup.txt");
            if (rename("data/applications.txt", "data/applications_backup.txt") != 0) {
                remove("data/temp.txt");
                cout << "\nError preparing application file. Original records are unchanged." << endl;
                return;
            }
            if (rename("data/temp.txt", "data/applications.txt") != 0) {
                rename("data/applications_backup.txt", "data/applications.txt");
                remove("data/temp.txt");
                cout << "\nError saving application status. Original records have been restored." << endl;
                return;
            }
            remove("data/applications_backup.txt");
            cout << "\nApplication status updated successfully to " << newStatus << "!" << endl;
        }
};