#pragma once

#include <iostream>
#include <string>
#include <windows.h>
#include "ClientManager.h"
#include "EmployeeManager.h"
#include "AdminManager.h"
#include "DataEntry.h"

using namespace std;

class Screens {

public:

    static void bankName() {
        system("color 1F");
        cout << endl << endl << endl << endl;
        cout << "\t\t\t\t\t   ***** OUR BANK ***** \n";
        Sleep(2000);
        system("cls");
    }

    static void welcome() {
        system("cls");
        cout << "\n\n\n\n";
        cout << "\t\t\t\t\t\t============================================\n";
        cout << "\t\t\t\t\t\t   Welcome to the BANK MANAGEMENT SYSTEM \n";
        cout << "\t\t\t\t\t\t=============================================\n";
        Sleep(2000);
        system("cls");
    }



    static void loginOptions() {
        cout << "\n\n================== LOGIN MENU ==================\n";
        cout << "(1) Client\n";
        cout << "(2) Employee\n";
        cout << "(3) Admin\n";
        cout << "(0) Exit\n";
        cout << "===============================================\n";
        cout << "Enter your choice: ";
    }

    static int loginAs() {
        int choice;
        cin >> choice;
        while (cin.fail()) {
            cin.clear();
            cin.ignore(1000, '\n');
            cout << "Invalid input. Please enter a number: ";
            cin >> choice;
        }
        return choice;
    }

    static void invalid(int c) {
        cout << "\n[!] Invalid option (" << c << "). Please try again.\n";
        Sleep(1500);
        system("cls");
    }

    static void logout() {
        cout << "\nYou have been logged out. See you again!\n";
        Sleep(1500);
        system("cls");
    }

    static void loginScreen(int c) {
        if (c < 1 || c > 3) {
            invalid(c);
            return;
        }

        int id;
        string password;

        cout << "\nPlease enter your ID: ";
        cin >> id;
        password = DataEntry::enterPassword();

        switch (c) {
        case 1: {
            Client* client = ClientManager::login(id, password);
            if (client) ClientManager::clientOptions(client);
            break;
        }
        case 2: {
            Employee* employee = EmployeeManager::login(id, password);
            if (employee) EmployeeManager::employeeOptions(employee);
            break;
        }
        case 3: {
            Admin* admin = AdminManager::login(id, password);
            if (admin) AdminManager::adminOptions(admin);
            break;
        }
        }
    }

    static void runApp() {
        bankName();
        welcome();
        while (true) {
            loginOptions();
            int choice = loginAs();
            if (choice == 0) {
                cout << "\nThank you for using the Bank System. Goodbye!\n";
                break;
            }
            loginScreen(choice);
        }
    }
};
