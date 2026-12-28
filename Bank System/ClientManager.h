#pragma once

#include <iostream>
#include <string>
#include <vector>
#include "Client.h"
#include "FileManager.h"
#include "DataEntry.h"
#include "Validation.h"
#include "Person.h"

using namespace std;

class ClientManager {
public:
    static void printClientMenu() {
        cout << "(1) Display my info\n";
        cout << "(2) Check balance\n";
        cout << "(3) Update Password\n";
        cout << "(4) Withdraw\n";
        cout << "(5) Deposit\n";
        cout << "(6) Transfer amount\n";
        cout << "(7) Logout\n";
        cout << "----------------------------\n";
        cout << "Enter your choice:  ";
        
    }

    static void updatePassword(Client* client) {
        string newPassword = DataEntry::enterPassword();
        client->set_password(newPassword);
        FileManager fileManager;
        fileManager.updateClientFile();
        cout << "Password updated successfully!\n";
    }

    static Client* login(int id, const string& password) {
        FileManager fileManager;
        vector<Client>& allClients = fileManager.getAllClients();

        for (Client& client : allClients) {
            if (client.get_id() == id && client.get_password() == password) {
                cout << "Client login successful!\n";
                return &client;
            }
        }
        cout << "Invalid ID or password!\n";
        return nullptr;
    }

    static bool clientOptions(Client* client) {
        int choice;
        while (true) {
            printClientMenu();
            cin >> choice;
            switch (choice) {
            case 1:
                client->display_info();
                break;
            case 2:
                client->checkBalance();
                break;
            case 3:
                updatePassword(client);
                break;
            case 4: {
                double amount;
                cout << "Enter the withdrawal amount: ";
                cin >> amount;
                if (amount > client->get_balance()) {
                    cout << "Insufficient funds! Please enter a valid amount.\n";
                }
                else {
                    client->withdraw(amount);
                    FileManager fileManager;
                    fileManager.updateClientFile();
                    cout << "Withdrawal successful! New balance: " << client->get_balance() << "\n";
                }
                break;
            }
            case 5: {
                double amount;
                cout << "Enter the deposit amount: ";
                cin >> amount;
                client->deposit(amount);
                FileManager fileManager;
                fileManager.updateClientFile();
                cout << "Deposit successful! New balance: " << client->get_balance() << "\n";
                break;
            }
            case 6: {
                int recipientId;
                double amount;
                cout << "Enter recipient ID: ";
                cin >> recipientId;
                cout << "Enter transfer amount: ";
                cin >> amount;

                if (amount > client->get_balance()) {
                    cout << "Insufficient funds! Please enter a valid transfer amount.\n";
                }
                else {
                    FileManager fileManager;
                    vector<Client>& allClients = fileManager.getAllClients();
                    Client* recipient = nullptr;

                    for (Client& c : allClients) {
                        if (c.get_id() == recipientId) {
                            recipient = &c;
                            break;
                        }
                    }

                    if (recipient) {
                        client->transferTo(amount, *recipient);
                        fileManager.updateClientFile();
                        cout << "Transfer successful! You have transferred " << amount << " to client ID " << recipientId << "\n";
                    }
                    else {
                        cout << "Recipient not found! Please check the ID and try again.\n";
                    }
                }
                break;
            }
            case 7:
                cout << "Logged out successfully.\n";
                return false;
            default:
                cout << "Invalid choice! Try again.\n";
            }
        }
    }
};




