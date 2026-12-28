#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Admin.h"
#include "Employee.h"
#include "FileManager.h"
#include "DataEntry.h"
#include "Validation.h"

using namespace std;

class AdminManager {
public:
    static void printAdminMenu() {
        cout << "\n--- Admin Menu ---\n";
        cout << "(1) View all employees\n";
        cout << "(2) View all clients\n";
        cout << "(3) Add new employee\n";
        cout << "(4) Logout\n";
        cout << "Enter your choice: ";
    }

    static Admin* login(int id, string password) {
        FileManager fileManager;
        vector<Admin>& admins = fileManager.getAllAdmins();

        for (Admin& admin : admins) {
            if (admin.get_id() == id && admin.get_password() == password) {
                cout << "Admin login successful!\n";
                return &admin;
            }
        }
        cout << "Invalid ID or password!\n";
        return nullptr;
    }

    static bool adminOptions(Admin* admin) {
        int choice;
        while (true) {
            printAdminMenu();
            cin >> choice;
            switch (choice) {
            case 1:
                FilesHelper::getEmployees();
                admin->listEmployees();
                break;
            case 2:
                FilesHelper::getClients();
                admin->listClients();
                break;
            case 3: {
                int lastId = FilesHelper::getLast("EmployeeLastID.txt");
                string name = DataEntry::enterName();
                string password = DataEntry::enterPassword();
                double salary = DataEntry::enterSalary();

                Employee newEmployee(lastId, name, password, salary);
                admin->addEmployee(newEmployee);
                FileManager fileManager;
                fileManager.addEmployee(newEmployee);
                FilesHelper::saveLast("EmployeeLastID.txt", lastId + 1);

                cout << "New employee added successfully!\n";
                break;
            }
            case 4:
                cout << "Logged out successfully.\n";
                return false;
            default:
                cout << "Invalid choice! Try again.\n";
            }
        }
    }
};


