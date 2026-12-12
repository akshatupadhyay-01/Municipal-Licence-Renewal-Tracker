# Municipal Licence Renewal Tracker (P253)

A C++ console-based application designed to manage municipal trade licences, track renewal dates, calculate expiry penalties, and maintain renewal records using file handling.

## Project Information

| Field | Details |
|---|---|
| Project ID | P253 |
| Project Name | Municipal Licence Renewal Tracker |
| Domain | Government Services |
| Programming Language | C++ |
| Project Type | Console-Based Application |
| Core Concepts | Static Members, Constant Members, OOP, File Handling, Exception Handling |

## Overview

The Municipal Licence Renewal Tracker is a simple management system that helps municipalities maintain trade licence records and monitor their renewal status.

Every trade licence has a fixed validity period and a constant base renewal fee. The application calculates licence expiry dates, identifies expired licences, determines applicable penalties, and records successful renewals in a file.

The project demonstrates the practical implementation of C++ object-oriented programming concepts, particularly constant and static members.

## Objectives

- Manage municipal trade licence records.
- Assign a fixed validity period and base fee to each licence.
- Calculate and monitor licence expiry dates.
- Identify expired licences.
- Calculate penalties for expired licences.
- Maintain a count of successfully renewed licences.
- Store renewal records using file handling.
- Handle invalid dates and runtime errors using exceptions.

## Features

### 1. Licence Registration
- Add new trade licences.
- Store licence ID and owner's name.
- Record the issue date.
- Set the validity period and base fee.

### 2. Expiry Tracking
- Automatically calculate the expiry date.
- Check whether a licence has expired.
- Display licence information using constant member functions.

### 3. Licence Renewal
- Renew existing licences.
- Calculate the next expiry date.
- Increment the static renewal counter.
- Append renewal information to a file.

### 4. Expired Licence Management
- Display all expired licences.
- Calculate penalties based on overdue days.
- Display the total penalty due.

### 5. Renewal Statistics
- Maintain a static counter for renewed licences.
- Display the total number of renewals using a static function.

### 6. Exception Handling
- Detect invalid dates.
- Handle invalid licence details.
- Handle file-opening errors.
- Display meaningful error messages.

## C++ Concepts Used

| Concept | Application |
|---|---|
| Classes and Objects | `Licence` class and its objects |
| Constructors | Initialize licence information |
| Constant Data Members | Fixed validity period and base fee |
| Const Member Functions | Display details and check expiry |
| Static Data Members | Count total renewals |
| Static Member Functions | Retrieve renewal count |
| File Handling | Store renewal records in `renewals.txt` |
| Exception Handling | Handle invalid dates and runtime errors |
| STL Vector | Maintain multiple licence objects |

## Project Structure

```text
Municipal-Licence-Renewal-Tracker/
│
├── main.cpp
├── renewals.txt
└── README.md
```

**Note:** `renewals.txt` is generated automatically when the first successful renewal is recorded.

## Requirements

- C++ compiler supporting C++11 or later.
- Code::Blocks, Dev-C++, Visual Studio Code, or another C++ IDE.
- Basic understanding of compiling and running C++ programs.

## Installation and Execution

### Step 1: Clone the Repository

```bash
git clone https://github.com/your-username/Municipal-Licence-Renewal-Tracker.git
```

### Step 2: Navigate to the Project Directory

```bash
cd Municipal-Licence-Renewal-Tracker
```

### Step 3: Compile the Program

Using GCC:

```bash
g++ -std=c++11 main.cpp -o licence_tracker
```

### Step 4: Run the Application

**Windows:**
```bash
licence_tracker.exe
```

**Linux/macOS:**
```bash
./licence_tracker
```

## Application Menu

```text
===== MUNICIPAL LICENCE RENEWAL TRACKER =====

1. Add New Licence
2. Display All Licences
3. Renew Licence
4. Show Expired Licences
5. Show Total Renewals
6. Exit

Enter your choice:
```

## File Storage

The application uses a text file named `renewals.txt` to store successful renewal records.

Each record contains:

- Licence ID
- Owner Name
- Previous Expiry Date (renewal start date)
- New Expiry Date
- Base Renewal Fee

The file is opened in append mode (`ios::app`) to preserve previously recorded renewals.

## Penalty Calculation

The application applies a sample penalty rate of **₹10 per overdue day**.

Formula:

```text
Penalty = Number of Overdue Days × ₹10
```

The penalty rate is configurable in the source code.

## Limitations

- Licence records are stored in memory and are not restored after restarting the application.
- The static renewal counter resets when the program terminates.
- Renewal history is stored in a text file rather than a database.
- The penalty rate is fixed for demonstration purposes.

## Future Enhancements

- Integrate a database for permanent licence storage.
- Add a graphical user interface.
- Implement administrator login and authentication.
- Generate automatic renewal reminders.
- Support online renewal payments.
- Add search and filter functionality.
- Generate licence renewal reports.
- Restore historical renewal statistics from stored records.

## Learning Outcomes

Through this project, the following concepts can be understood and implemented:

- Practical use of constant data members.
- Implementation of static data members and functions.
- Object-oriented programming in C++.
- Constructor-based object initialization.
- File operations using C++ streams.
- Exception handling and input validation.
- Application of programming concepts to government services.

## Conclusion

The Municipal Licence Renewal Tracker provides a basic solution for managing municipal trade licence renewals. It demonstrates how C++ object-oriented programming, constant members, static members, file handling, and exception handling can be combined to solve a practical administrative problem.

---

**Project ID:** P253  
**Domain:** Government Services  
**Language:** C++  
**Project:** Municipal Licence Renewal Tracker