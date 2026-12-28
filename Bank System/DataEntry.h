#pragma once
#include <iostream>
#include <string>
#include "Validation.h"

using namespace std;

class DataEntry : public Validation {
public:
    static string enterName() {
        string name;
        system("cls");
        cout << "Enter your name: ";
        cin.ignore();
        getline(cin, name);
        while (!is_valid_name(name)) {
            system("cls");
            cout << "Invalid name!\n"
                << "Must be 5 - 20 characters and contain only letters and spaces.\n"
                << "Enter your name again: ";
            getline(cin, name);
        }
        return name;
    }

    static string enterPassword() {
        string password;
        system("cls");
        cout << "Enter your password: ";
        cin >> password;
        while (!is_valid_password(password)) {
            system("cls");
            cout << "Invalid password!\n"
                << "Must be 8 - 20 characters and cannot contain spaces.\n"
                << "Enter your password again: ";
            cin >> password;
        }
        return password;
    }

    static double enterSalary() {
        double salary;
        system("cls");
        cout << "Enter your salary: ";
        cin >> salary;
        while (!is_valid_salary(salary)) {
            system("cls");
            cout << "Invalid salary!\n"
                << "Salary must be at least 5000.\n"
                << "Enter your salary again: ";
            cin >> salary;
        }
        return salary;
    }

    static double enterBalance() {
        double balance;
        system("cls");
        cout << "Enter your balance: ";
        cin >> balance;
        while (!is_valid_balance(balance)) {
            system("cls");
            cout << "Invalid balance!\n"
                << "Balance must be at least 1500.\n"
                << "Enter your balance again: ";
            cin >> balance;
        }
        return balance;
    }
};



