#pragma once

#include <iostream>
#include<vector>
#include <string>
#include <stdexcept>
#include "Validation.h"
#include "Person.h"
using namespace std;

class Client : public Person {
    double balance;
    static vector<Client> allclients;
public:
    Client() : Person() {
        balance = 0;
    }

    Client(int id, const string& name, const string& password, double balance)
        : Person(id, name, password) {
        set_balance(balance);
    }

    void set_balance(double balance) {
        if (Validation::is_valid_balance(balance))
            this->balance = balance;
        else
            throw invalid_argument("Invalid balance. Must be at least 1500!");
    }

    double get_balance() const { return balance; }

    void deposit(double amount) {
        if (amount > 0) {
            balance += amount;
            cout << "Deposited: " << amount << ", New balance: " << balance << endl;
        }
        else {
            cout << "Deposit amount must be positive!" << endl;
        }
    }

    bool withdraw(double amount) {
        if (amount > 0 && balance >= amount) {
            balance -= amount;
            cout << "Withdrew: " << amount << ", New balance: " << balance << endl;
            return true;
        }
        else {
            cout << "Amount exceeded balance or invalid amount!" << endl;
            return false;
        }
    }

    void transferTo(double amount, Client& recipient) {
        if (amount > 0 && withdraw(amount)) {
            recipient.deposit(amount);
            cout << "Transferred: " << amount << " to " << recipient.get_name() << endl;
        }
        else {
            cout << "Transfer failed! Insufficient balance or invalid amount." << endl;
        }
    }

    void checkBalance() const {
        cout << "Current Balance: " << balance << endl;
    }

    void display_info() const {
        Person::display_info();
        cout << "Balance: " << balance << endl;
    }
    static vector<Client>& getAllClients() {
        return allclients;
    }
  
};
