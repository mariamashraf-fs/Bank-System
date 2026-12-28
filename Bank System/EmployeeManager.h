#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Employee.h"
#include "Client.h"
#include "FileManager.h"
#include "DataEntry.h"
#include "Validation.h"
#include "Person.h"

using namespace std;

class EmployeeManager {
public:
    static void printEmployeeMenu() {
        cout << "\n--- Employee Menu ---\n";
        cout << "(1) Add new client\n";
        cout << "(2) List all clients\n";
        cout << "(3) Search for client\n";
        cout << "(4) Edit client info\n";
        cout << "(5) Logout\n";
        cout << "Enter your choice: ";
    }

    static void newClient(Employee* employee) {
        int id = FilesHelper::getLast("ClientLastID.txt");
        string name = DataEntry::enterName();
        string password = DataEntry::enterPassword();
        double balance = DataEntry::enterBalance();

        Client newClient(id, name, password, balance);
        employee->addClient(newClient);
        FileManager fileManager;
        fileManager.addClient(newClient);
        FilesHelper::saveLast("ClientLastID.txt", id + 1);
        cout << "New client added successfully!\n";
    }

    static void listAllClients() {
        FileManager fileManager;
        vector<Client> clients = fileManager.getAllClients();
        if (clients.empty()) {
            cout << "No clients found.\n";
        }
        else {
            for (const Client& client : clients) {
                client.display_info();
                cout << "----------------------\n";
            }
        }
    }

    static void searchForClient() {
        int id;
        cout << "Enter client ID to search: ";
        cin >> id;

        FileManager fileManager;
        vector<Client> clients = fileManager.getAllClients();

        for (const Client& client : clients) {
            if (client.get_id() == id) {
                client.display_info();
                return;
            }
        }
        cout << "Client not found!\n";
    }
    static void editClientInfo() {
        int id;
        cout << "Enter client ID to edit: ";
        cin >> id;

        FileManager fileManager;
        vector<Client>& clients = fileManager.getAllClients();

        bool found = false;
        for (Client& client : clients) {
            if (client.get_id() == id) {
                found = true;
                string name = DataEntry::enterName();
                string password = DataEntry::enterPassword();
                double balance = DataEntry::enterBalance();

                client.set_name(name);
                client.set_password(password);
                client.set_balance(balance);

                fileManager.updateClientFile();
                cout << "Client info updated successfully!\n";
                break;
            }
        }

        if (!found) {
            cout << "Client not found!\n";
        }
    }


    static Employee* login(int id, string password) {
        FileManager fileManager;
        vector<Employee>& employees = fileManager.getAllEmployees();

        for (Employee& emp : employees) {
            if (emp.get_id() == id && emp.get_password() == password) {
                cout << "Employee login successful!\n";
                return &emp;
            }
        }
        cout << "Invalid ID or password!\n";
        return nullptr;
    }

    static bool employeeOptions(Employee* employee) {
        int choice;
        while (true) {
            printEmployeeMenu();
            cin >> choice;
            switch (choice) {
            case 1:
                newClient(employee);
                break;
            case 2:
                listAllClients();
                break;
            case 3:
                searchForClient();
                break;
            case 4:
                editClientInfo();
                break;
            case 5:
                cout << "Logged out successfully.\n";
                return false;
            default:
                cout << "Invalid choice! Try again.\n";
            }
        }
    }
};