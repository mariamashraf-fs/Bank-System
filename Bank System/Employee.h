#pragma once

#include <iostream>
#include <string>
#include <stdexcept>
#include <vector>  
#include "Validation.h"
#include "Person.h"
#include "Client.h"

using namespace std;

class Employee : public Person {
    double salary;
    static vector<Employee> allemployees;


public:
   
    Employee(int id, string name, string password, double salary)
        : Person(id, name, password) {
        set_salary(salary);
    }

    void set_salary(double salary) {
        if (Validation::is_valid_salary(salary))
            this->salary = salary;
        else
            throw invalid_argument("Invalid salary. Must be at least 5000!");
    }

    double get_salary() const { return salary; }

    void display_info() const {
        Person::display_info();
        cout << "Salary: " << salary << endl;
    }

    bool addClient(Client& client) {
        for (const auto& cli : Client::getAllClients()) {
            if (cli.get_id() == client.get_id()) {
                cout << "Client with this ID already exists!" << endl;
                return false;
            }
        }
        Client::getAllClients().push_back(client);
        return true;
    }

    Client* searchClient(int id) {
        for (auto& client : Client::getAllClients()) {
            if (client.get_id() == id) {
                return &client;
            }
        }
        return nullptr;
    }

    void listClients() const {
        if (Client::getAllClients().empty()) {
            cout << "No clients found!" << endl;
            return;
        }
        cout << "Listing all clients:" << endl;
        for (const auto& client : Client::getAllClients()) {
            client.display_info();
        }
    }

    bool editClient(int id, string name, string password, double balance) {
        Client* client = searchClient(id);
        if (client) {
            client->set_name(name);
            client->set_password(password);
            client->set_balance(balance);
            cout << "Client information updated!" << endl;
            return true;
        }
        else {
            cout << "Client not found!" << endl;
            return false;
        }
    }
    static vector<Employee>& getAllEmployees() {
        return allemployees;
    }
    
};


