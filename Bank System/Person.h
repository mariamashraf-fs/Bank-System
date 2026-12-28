#pragma once

#include <iostream>
#include <string>
#include <stdexcept>
#include "Validation.h"
using namespace std;

class Person {
protected:
    int id;
    string name, password;
public:
    Person() : id(0), name(""), password("") {}

    Person(int id, const string& name, const string& password) {
        set_id(id);
        set_name(name);
        set_password(password);
    }

    void set_id(int id) {
        if (id > 0)
            this->id = id;
        else
            throw invalid_argument("ID must be a positive number!");
    }

    void set_name(const string& name) {
        if (Validation::is_valid_name(name))
            this->name = name;
        else
            throw invalid_argument("Invalid name. Must be 5-20 characters and contain only letters and spaces!");
    }

    void set_password(const string& password) {
        if (Validation::is_valid_password(password))
            this->password = password;
        else
            throw invalid_argument("Invalid password. Must be 8-20 characters and cannot contain spaces!");
    }

    int get_id() const { return id; }
    string get_name() const { return name; }
    string get_password() const { return password; }

    void display_info() const {
        cout << "ID: " << id << "\nName: " << name << endl;
    }
};
