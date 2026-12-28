#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Validation.h"
#include "Person.h"
#include "Client.h"
#include "Employee.h"

using namespace std;

class Admin : public Employee {

    static vector<Admin> allAdmins;
public:
    Admin(int id, const string& name, const string& password, double salary)
        : Employee(id, name, password, salary) {
    }

    void addEmployee( Employee& employee) {
        for (const auto& emp : Employee::getAllEmployees()) {
            if (emp.get_id() == employee.get_id()) {
                cout << "Employee with this ID already exists!" << endl;
                return;
            }
        }
        Employee::getAllEmployees().push_back(employee);
        cout << "Employee added successfully!" << endl;
    }

    Employee* searchEmployee(int id) {
        for (auto& emp : Employee::getAllEmployees()) {
            if (emp.get_id() == id) {
                cout << "Employee found!" << endl;
                return &emp;
            }
        }
        cout << "Employee not found!" << endl;
        return nullptr;
    }

    bool editEmployee(int id, const string& name, const string& password, double salary) {
        Employee* employee = searchEmployee(id);
        if (employee) {
            employee->set_name(name);
            employee->set_password(password);
            employee->set_salary(salary);
            cout << "Employee information updated!" << endl;
            return true;
        }
        else {
            cout << "Employee not found!" << endl;
            return false;
        }
    }

    void listEmployees() const {
        const auto& emps = Employee::getAllEmployees();
        cout << "Number of employees: " << emps.size() << endl;  
        if (emps.empty()) {
            cout << "No employees found." << endl;
            return;
        }
        cout << "Listing all employees:" << endl;
        for (const auto& emp : emps) {
            emp.display_info();  
        }
    }


    static vector<Admin>& getAllAdmins() {
        return allAdmins;
    }
};

