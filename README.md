Laundry Order Tracking & Pricing System

Project Overview

The Laundry Order Tracking & Pricing System is a console-based application developed using C++. It helps laundry shops manage customer orders, calculate laundry charges, track order status, and maintain payment records.

The project uses Object-Oriented Programming (OOP) concepts and file handling to store order information permanently.

Technologies Used

- Programming Language: C++
- Compiler: GCC / MinGW
- Concepts: OOP, Classes, Objects, Functions
- File Handling: ifstream and ofstream
- Storage: Text File (laundry.txt)

Features

1. Add New Laundry Orders
2. Customer Information Management
3. Automatic Bill Calculation
4. View All Orders
5. Search Orders by Order ID
6. Update Laundry Order Status
7. Payment Tracking
8. Generate Customer Bills
9. Save and Load Data Using File Handling

Laundry Price List

Clothing Item| Price
Shirt| ₹15
T-Shirt| ₹12
Jeans| ₹25
Trousers| ₹20
Bedsheet| ₹40

Order Status

- Received
- Washing
- Ironing
- Ready for Delivery
- Delivered

Project Structure

Laundry_Project/
│
├── LaundrySystem.cpp
├── LaundrySystem.exe
├── laundry.txt
└── README.md

How to Run the Project

Step 1: Install a C++ Compiler

Install GCC, MinGW, or use Code::Blocks / VS Code with a C++ compiler.

Step 2: Compile the Program

Open the terminal in the project folder and execute:

g++ -std=c++11 LaundrySystem.cpp -o LaundrySystem

Step 3: Run the Program

For Windows:

LaundrySystem.exe

For Linux:

./LaundrySystem

Main Menu

================================
   LAUNDRY MANAGEMENT SYSTEM
================================
1. Add New Order
2. View All Orders
3. Search Order
4. Update Order Status
5. Update Payment
6. Generate Bill
7. Exit
================================

OOP Concepts Used

Concept| Description
Class| Order and LaundrySystem
Object| Individual laundry orders
Encapsulation| Private data and functions
Constructor| Loads saved records
Functions| Perform different operations
File Handling| Stores and retrieves records

Data Storage

The application automatically creates a "laundry.txt" file to store:

- Customer details
- Order ID
- Clothes quantities
- Total bill
- Paid amount
- Order status

Existing records are loaded when the application starts.

Advantages

- Easy to use.
- Saves time and effort.
- Reduces manual billing errors.
- Makes order tracking easier.
- Maintains customer records.
- Stores data permanently in a text file.

Future Improvements

- Graphical User Interface (GUI).
- Database integration.
- Customer login system.
- Online order booking.
- SMS notifications.
- Digital payment integration.

Conclusion

The Laundry Order Tracking & Pricing System provides a simple and efficient way to manage laundry shop operations. It demonstrates practical applications of C++ programming, Object-Oriented Programming, and File Handling.

---

Project Type: Console-Based C++ Application
Project Name: Laundry Order Tracking & Pricing System
Language: C++
Storage: Text File
