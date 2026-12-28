#pragma once

#include <string>
#include <vector>
#include <fstream>
#include "Validation.h"
#include "Person.h"
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include "Parser.h"
#include "FilesHelper.h"
#include "DataSourceInterface.h"

using namespace std;

class FileManager : public DataSourceInterface {
public:
    void addClient(const Client& c) override {
        FilesHelper::saveClient(c);
    }

    void addEmployee(const Employee& e) override {
        FilesHelper::saveEmployee("Employees.txt", "EmployeeLastID", e);
    }

    void addAdmin(const Admin& a) override {
        FilesHelper::saveEmployee("Admins.txt", "AdminLastID", a);
    }

    vector<Client>& getAllClients() override {
        return FilesHelper::getClients();
    }

    vector<Employee>& getAllEmployees() override {
        return FilesHelper::getEmployees();
    }

    vector<Admin>& getAllAdmins() override {
        return FilesHelper::getAdmins();
    }

    void removeAllClients() override {
        ofstream file("Clients.txt", ios::trunc);
        file.close();
    }

    void removeAllEmployees() override {
        ofstream file("Employees.txt", ios::trunc);
        file.close();
    }

    void removeAllAdmins() override {
        ofstream file("Admins.txt", ios::trunc);
        file.close();
    }

    void updateClientFile() {
        removeAllClients();
        for (const auto& client : Client::getAllClients()) {
            addClient(client);
        }
    }

    void updateEmployeeFile() {
        removeAllEmployees();
        for (const auto& emp : Employee::getAllEmployees()) {
            addEmployee(emp);
        }
    }

    void updateAdminFile() {
        removeAllAdmins();
        for (const auto& admin : Admin::getAllAdmins()) {
            addAdmin(admin);
        }
    }
};


