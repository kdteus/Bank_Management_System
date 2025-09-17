# Bank_Management_System
## Overview

This project is a Bank Management System implemented in C++ using Object-Oriented Programming (OOP) principles.
It simulates customers, accounts, transactions, and interest calculation while providing multiple menus for different roles.

The program provides:
- A User Menu for depositing, withdrawing, transferring, and viewing accounts.
- An Admin Menu for creating customers/accounts, applying interest, and monitoring all data.
- A Guest Mode with pre-built test cases to demonstrate system functionality.
The goal of this project is to apply encapsulation, inheritance, polymorphism, operator overloading, and simulate a real-world banking system.

## Build & Run Instruction

### On Linux/macOS/WSL
```bash
g++ main.cpp -o main
./main
```

### On Windows (MinGW g++)
```bash
g++ main.cpp -o main.exe
.\main.exe
```

## AI Disclosure

This project was built with the assistance of ChatGPT for:
- Debugging and structuring the C++ code.
- Adding features such as transaction history, interest calculation, and operator overloading (+=, -=, ==).
- Generating menu-driven test cases.

All final implementation decisions, code integration, and testing were done manually by the developer.

## Features
### Account Management

- Base class: Account.
- Derived class: SavingAccount with interest calculation.
- Attributes: account ID, owner, balance, transaction history.
- Methods: deposit, withdraw, transfer, apply interest.
- Operator overloading:
  - += → deposit money.
  - -= → withdraw money.
  - == → compare balances.

### Customer Management

- Each customer can hold multiple accounts.
- Store customer ID, name, and owned accounts.
- Print customer info with linked accounts and transactions.

### Bank Management

- Manage all customers and accounts.
- Admin can:
  - Create new customers/accounts.
  - Apply interest to all savings accounts.
  - Print a complete report of customers and accounts.

### Transaction Management

- Each account stores a transaction history.
- Transaction includes: amount, type (Deposit/Withdraw/Transfer), and date.

### Menus

- Admin Menu
  - Create customers.
  - Create accounts.
  - Deposit / Withdraw.
  - Transfer between accounts.
  - Apply interest.
  - Print all customers/accounts.

- User Menu
  - Deposit / Withdraw.
  - Transfer money.
  - View own accounts.

- Guest Menu
  - Run automatic test cases to demonstrate deposits, withdrawals, transfers, and operator overloads.
  - 
## Reflection

Through this project, I learned how to:
- Apply OOP concepts in a practical financial system.
- Use inheritance to extend base accounts into specialized ones.
- Apply operator overloading to make account operations more natural.
- Manage dynamic memory for customers and accounts.
- Challenges included designing a clean menu system and ensuring transactions were always recorded correctly.
