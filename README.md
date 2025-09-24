# ATM Simulator in C
## Overview

This project is a simple **ATM Simulator** written in C.
It demonstrates the use of **structures, file handling (text + binary), and authentication**.
Users can create accounts, log in with a password, and perform basic banking operations.

## Features
* Account creation with unique account number (auto-incremented)
* Password-based login with 3 attempts allowed
* Minimum deposit requirement of ₹500 during account creation
* Banking operations after login:
  * Check Balance
  * Deposit Money
  * Withdraw Money (maintains minimum balance of ₹500)
* Persistent data storage using files:
  * `acc.dat` → Binary file for storing accounts
  * `acc.txt` → Text file for debugging/log view
  * `last_acc_num.txt` → Stores the last assigned account number

## Technologies Used
* **Language:** C
* **Concepts:** Structures, Functions, File Handling (Text & Binary), Authentication

## Sample Output
---------WELCOME TO ATM----------
0. EXIT
1. CREATE AN ACCOUNT
2. LOGIN
Enter your choice: 1

create account function call executed
Your account number: 1001
Set a strong password: 1234
Enter the cash you want to deposit (>500): 2000
Account created successfully

Enter your choice: 2
Login function call executed
Enter your account number: 1001
Enter password: 1234
LOGIN SUCCESSFUL

0. EXIT
1. CHECK BALANCE
2. DEPOSIT
3. WITHDRAW
Enter your choice: 1
Current Balance: 2000.00
```

## Future Improvements

* Add account deletion and modification features
* Encrypt stored passwords for better security
* Improve the user interface (clearer menus, colors, etc.)

## Author

* **Name:** Vikas
* **Project Type:** Internship / Academic Project
* **Language:** C
