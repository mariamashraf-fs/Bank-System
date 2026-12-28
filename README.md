# Bank System

A console-based bank management system written in **C++** using Object-Oriented Programming, with data stored in text files.

## Try It
**[Download for Windows (BankSystem.zip)](https://github.com/mariamashraf-fs/Bank-System/releases/latest/download/BankSystem.zip)**

Extract all files, then run `Bank System.exe`. No Visual Studio needed.

## Demo
Watch a full walkthrough of the Client, Employee, and Admin menus: [Bank System demo video](https://raw.githubusercontent.com/mariamashraf-fs/Bank-System/master/Bank-System-Demo.mp4)

## Features
- **Client:** view account info, check balance, deposit, withdraw, transfer money, and change password
- **Employee:** add, list, search, and edit clients
- **Admin:** view all employees and clients, and add new employees
- Input validation for names, passwords, balances, and salaries

## OOP Concepts
- **Inheritance:** `Person` → `Client` and `Employee` → `Admin`
- **Encapsulation:** private data with validated setters
- **Abstraction:** `DataSourceInterface`, implemented by `FileManager`

## Tech Stack
C++, STL, File I/O, Visual Studio (Windows only)

## Run From Source
1. Clone the repository:
   ```bash
   git clone https://github.com/mariamashraf-fs/Bank-System.git
   ```
2. Open `Bank System.sln` in Visual Studio.
3. Press **Ctrl + F5**.

## Demo Accounts (sample data)
| Role | ID | Password |
|---|---|---|
| Client | 1 | `aaa1456546` |
| Employee | 2 | `emp1234788564` |
| Admin | 1 | `admin111111` |

## Author
**Mariam Ashraf** ([GitHub](https://github.com/mariamashraf-fs))
