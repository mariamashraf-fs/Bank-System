#pragma once

#include <string>
#include <iostream>
#include <fstream>
#include <vector>
#include <sstream>
#include <stdexcept>
#include "Validation.h"
#include "Person.h"
#include "Client.h"
#include "Employee.h"
#include "Admin.h"
#include "Parser.h"

using namespace std;

class FilesHelper {
public:
    static void saveLast(const string& fileName, int id) {
        try {
            ofstream file(fileName, ios::trunc);
            if (file) {
                file << id;
                file.close();
            }
            else {
                throw runtime_error("Unable to open the file " + fileName);
            }
        }
        catch (const exception& e) {
            cout << e.what() << endl;
        }
    }

    static int getLast(const string& fileName) {
        try {
            ifstream file(fileName);
            int id = 1;
            if (file) {
                file >> id;
                if (id <= 0) {
                    id = 1;
                }
            }
            return(id);
        }
        catch (const exception& e) {
            cout << e.what() << endl;
            return 1;
        }
    }

    static void saveClient(const Client& c) {
        try {
            ofstream file("Clients.txt", ios::app);
            if (file) {
                file << c.get_id() << "/" << c.get_name() << "/" << c.get_password() << "/" << c.get_balance() << endl;
                int lastId = getLast("ClientLastID.txt");
                saveLast("ClientLastID.txt", lastId + 1);
            }
            else {
                throw runtime_error("Unable to open Clients.txt");
            }
        }
        catch (const exception& e) {
            cout << e.what() << endl;
        }
    }
    static void saveEmployee(const string& fileName, const string& lastIdFile, const Employee& e) {
        try {
            ofstream file(fileName, ios::app);
            if (file) {
                file << e.get_id() << "/" << e.get_name() << "/" << e.get_password() << "/" << e.get_salary() << endl;
                int lastId = getLast(lastIdFile);  
                saveLast(lastIdFile, lastId + 1); 
            }
            else {
                throw runtime_error("Unable to open " + fileName);
            }
        }
        catch (const exception& e) {
            cout << e.what() << endl;
        }
    }



     static vector<Client>& getClients() {
         Client::getAllClients().clear(); 
         try {
             ifstream file("Clients.txt");
             string line;
             while (getline(file, line)) {
                 Client::getAllClients().emplace_back(Parser::parseToClient(line));
             }
         }
         catch (const exception& e) {
             cout << e.what() << endl;
         }
         return Client::getAllClients();
     }

     static vector<Employee>& getEmployees() {
         Employee::getAllEmployees().clear();

         try {
             ifstream file("Employees.txt");
             string line;
             while (getline(file, line)) {
                 Employee::getAllEmployees().emplace_back(Parser::parseToEmployee(line));
             }
         }
         catch (const exception& e) {
             cout << e.what() << endl;
         }

         return Employee::getAllEmployees();
     }


     static vector<Admin>& getAdmins() {
         Admin::getAllAdmins().clear();

         try {
             ifstream file("Admins.txt");
             string line;
             while (getline(file, line)) {
                 Admin::getAllAdmins().emplace_back(Parser::parseToAdmin(line));
             }
         }
         catch (const exception& e) {
             cout << e.what() << endl;
         }

         return Admin::getAllAdmins();
     }


    static void clearFile(const string& fileName, const string& lastIdFile) {
        try {
            ofstream file(fileName, ios::trunc);
            if (file) {
                file.close();
                saveLast(lastIdFile, 0);
            }
            else {
                throw runtime_error("Unable to clear file " + fileName);
            }
        }
        catch (const exception& e) {
            cout << e.what() << endl;
        }
    }
};


