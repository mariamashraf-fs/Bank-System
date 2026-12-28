#pragma once

#include <iostream>
#include <string>
#include <cctype>
using namespace std;


class Validation {
public:
    static bool is_valid_name(const string& name) {
        if (name.length() < 5 || name.length() > 20) return false;
        for (char c : name) {
            if (!isalpha(c) && c != ' ') return false;
        }
        return true;
    }

    static bool is_valid_password(const string& password) {
        if (password.length() < 8 || password.length() > 20) return false;
        for (char c : password) {
            if (isspace(c)) return false;
        }
        return true;
    }

    static bool is_valid_salary(double salary) {
        return salary >= 5000;
    }

    static bool is_valid_balance(double balance) {
        return balance >= 1500;
    }
};
