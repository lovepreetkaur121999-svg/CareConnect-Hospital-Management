
# CareConnect – Hospital Management System

## Project Overview

CareConnect is a hospital management web application developed to simplify hospital administration and patient record management.

The system uses C++ as its backend and HTML, CSS and JavaScript as its frontend. It demonstrates the practical implementation of Object-Oriented Programming, inheritance, encapsulation, file handling and frontend-backend communication.

## Project Objectives

- Simplify hospital management activities.
- Maintain patient and doctor records.
- Manage hospital appointments.
- Automate hospital bill calculations.
- Maintain medical history.
- Generate downloadable hospital reports.
- Demonstrate practical applications of C++ programming.

## Key Features

### 1. Dynamic Dashboard
- Displays total registered patients.
- Displays total registered doctors.
- Displays total booked appointments.
- Automatically updates record counts.

### 2. Patient Management
- Register new patients.
- Generate unique patient IDs.
- View patient information.
- Store patient records using file handling.

### 3. Doctor Management
- Register doctors.
- Maintain specialization details.
- Generate unique doctor IDs.

### 4. Appointment Management
- Book patient appointments.
- Record doctor names.
- Maintain appointment dates and times.

### 5. Billing Management
- Record consultation fees.
- Record laboratory test charges.
- Record medicine charges.
- Automatically calculate total hospital bills.

### 6. Medical Records Management
- Maintain patient medical history.
- Store diagnosis and treatment details.
- Record prescribed medicines.

### 7. Hospital Reports
- Download patient reports.
- Download doctor reports.
- Download appointment reports.
- Download billing reports.
- Download medical records.
- Export records in Excel-compatible CSV format.

## Technologies Used

| Technology | Purpose |
|---|---|
| C++ | Backend development |
| HTML5 | Website structure |
| CSS3 | Website designing |
| JavaScript | Frontend functionality |
| WinSock2 | HTTP server communication |
| File Handling | Persistent data storage |
| Dev-C++ | Development environment |
| Git and GitHub | Version control |

## Object-Oriented Programming

The project implements seven C++ classes:

| Class | Responsibility |
|---|---|
| Person | Base class |
| Patient | Patient information |
| Doctor | Doctor information |
| Appointment | Appointment scheduling |
| Bill | Billing and calculations |
| MedicalRecord | Medical history |
| Hospital | Overall system management |

### OOP Concepts Implemented

- Classes and Objects
- Inheritance
- Encapsulation
- Constructors
- Member Functions
- Access Specifiers
- File Handling

## System Architecture

    User
      |
      v
    Web Browser
      |
      v
    HTML + CSS + JavaScript
      |
      v
    HTTP Requests
      |
      v
    C++ Backend Server
      |
      v
    File-Based Data Storage

## Project Structure

    CareConnect-Hospital-Management/
    |
    |-- backend/
    |   |-- main.cpp
    |   |-- server.cpp
    |
    |-- frontend/
    |   |-- index.html
    |   |-- style.css
    |   |-- script.js
    |
    |-- .gitignore
    |-- README.md

## How to Run the Project

1. Download or clone this repository.
2. Open the backend folder.
3. Open server.cpp in Dev-C++.
4. Configure the WinSock2 linker option:

       -lws2_32

5. Compile and run the C++ server.
6. Open a web browser.
7. Enter the following address:

       http://localhost:8080

8. Keep the backend server running while using the website.

## Data Storage

The system uses C++ file handling to store records locally in text files.

Records remain available after refreshing the website or restarting the application.

Data files and executable files are excluded from the public repository.

## Future Improvements

- Secure login and authentication.
- Database integration.
- Doctor availability checking.
- Patient search and filtering.
- Record editing and deletion.
- Online appointment booking.
- Secure cloud deployment.

## Project Status

Academic web application prototype.

The application runs locally on Windows using a C++ HTTP server.

This project is intended for educational purposes and should only be used with sample data. It is not designed for real-world clinical use.

## Conclusion

CareConnect demonstrates how C++ programming can be integrated with modern web technologies to develop an interactive hospital management application.

The project combines Object-Oriented Programming, file handling, automated calculations and web development to address basic hospital administration requirements.

