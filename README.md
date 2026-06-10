# Inventory & Sales Tracker (IST)
A console-based **Inventory & Sales Tracker** developed in **C++** to help small businesses efficiently manage inventory and sales. The application allows users to add and manage products, record sales, keep track of available stock, and save all data in text files so it remains available after restarting the program.
## 📖 Project Overview
Inventory & Sales Tracker is a simple console application that helps manage products and sales. Users can add new products, update inventory, record customer purchases, and view sales reports through an easy-to-use menu. It allows users to maintain product records, process customer purchases, and monitor sales performance through a menu-driven console interface.
The project demonstrates the use of arrays, functions, searching, sorting, and file handling in C++.
## ✨ Features
1. Product Management
* Add new products
* Update product price or quantity
* Delete existing products
* Automatic Product ID validation
* Prevent duplicate Product IDs
2. 📋 Inventory Management
* View all available products
* Search products by:
  -> Product ID
  -> Product Name (case-insensitive)
* Prevent negative stock
3. Sales Management
* Record product sales
* Automatic inventory update after every sale
* Calculate total bill
* Optional discount support
* Prevent selling more items than available in stock
4. Reports
* View complete sales history
* Display top-selling product(s)
* Calculate total revenue
* Display products directly from data files
5. Sorting
Products can be sorted by:
* Price
* Quantity
* Sales Count
6. File Handling
* Load inventory and sales records when the program starts
* Save all changes before exiting
* Persistent storage using text files
## Concepts Used
- C++
- Arrays
- Functions
- File Handling
- Conditional Statements
- Loops
- String Manipulation
## Project Structure
Inventory-Sales-Tracker/
│
├── main.cpp
├── products.txt
├── sales.txt
├── README.md
└── .gitignore
## Data Files
1.products.txt
This file stores all product details including ID, price, quantity, sales count, and product name.
->ProductID Price Quantity SalesCount ProductName
Example:
AB1234 250.5 30 8 Paracetamol
2.sales.txt
Each sale is saved in this file along with the product ID, quantity sold, and total bill.
Format:
->ProductID QuantitySold TotalAmount
Example:
AB1234 2 501
## Main Menu
1. Add Product
2. Update Product
3. Delete Product
4. View Products
5. Search Product
6. Record Sale
7. View Sales
8. Show Top Product
9. Show Total Revenue
10. Sort Products
11. Display Products From File
0. Exit
## Input Validation
The program validates:
* Product ID format (`AA1234`)
* Duplicate Product IDs
* Negative prices
* Negative quantities
* Invalid menu choices
* Invalid discount percentages
* Selling more items than available
* Invalid numeric input
## Programming Concepts Used
* Arrays
* Functions
* File Handling
* Modular Programming
* Searching
* Sorting (Bubble Sort)
* Input Validation
* String Processing
* Conditional Statements
* Loops
## Limitations
- Console-based interface only
- Uses arrays instead of dynamic data structures
- Maximum product limit: **1000**
- Maximum sales records: **2000**
- Single-user application
## License
This project was developed for academic purposes as part of the Programming Fundamentals course.
