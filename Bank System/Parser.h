#pragma once
#include <sstream>
#include <vector>
#include <iostream>
#include <string>
#include <stdexcept>
#include "Validation.h"
#include "Person.h"
#include "Client.h"
#include "Employee.h"
#include "Admin.h"

using namespace std;

class Parser {
private:
    static vector<string> split(const string& line) {
        stringstream stream(line);
        string getData;
        vector<string> data;

        while (getline(stream, getData, '/')) {
            data.push_back(getData);
        }

        return data;
    }

public:
    static Admin parseToAdmin(const string& line) {
        vector<string> section = split(line);
        if (section.size() == 4) {
            try {
                int id = stoi(section[0]);
                string name = section[1];
                string password = section[2];
                double salary = stod(section[3]);
                return Admin(id, name, password, salary);
            }
            catch (const invalid_argument& e) {
                throw invalid_argument("Invalid number format in Admin data: " + string(e.what()));
            }
        }
        throw invalid_argument("Invalid Admin data format! Expected 4 fields.");
    }

    static Employee parseToEmployee(const string& line) {
        vector<string> section = split(line);
        if (section.size() == 4) {
            try {
                int id = stoi(section[0]);
                string name = section[1];
                string password = section[2];
                double salary = stod(section[3]);
                return Employee(id, name, password, salary);
            }
            catch (const invalid_argument& e) {
                throw invalid_argument("Invalid number format in Employee data: " + string(e.what()));
            }
        }
        throw invalid_argument("Invalid Employee data format! Expected 4 fields.");
    }

    static Client parseToClient(const string& line) {
        vector<string> section = split(line);
        if (section.size() == 4) {
            try {
                int id = stoi(section[0]);
                string name = section[1];
                string password = section[2];
                double balance = stod(section[3]);
                return Client(id, name, password, balance);
            }
            catch (const invalid_argument& e) {
                throw invalid_argument("Invalid number format in Client data: " + string(e.what()));
            }
        }
        throw invalid_argument("Invalid Client data format! Expected 4 fields.");
    }
};  