# 🛒 Smart Supermarket Management System

A console-based Supermarket Management System developed using **C Programming**. This project manages product inventory, shopping carts, product searching, sorting, stock updates, and automatic bill generation.

## 📌 Project Overview

The Smart Supermarket Management System is designed to simplify basic supermarket operations. It allows users to add and manage products, maintain stock, purchase multiple products, and generate bills with 5% GST.

The project demonstrates the practical implementation of **Data Structures and Dynamic Memory Allocation** in C.

## ✨ Features

- Add a new product to inventory
- Add multiple products at once
- Display all available products
- Search products using Product ID
- Update product price and stock
- Delete products from inventory
- Sort products by price using Bubble Sort
- Add multiple products to shopping cart
- View shopping cart and subtotal
- Generate automatic bills with 5% GST
- Automatically update stock after checkout
- Dynamic memory allocation using `malloc()`
- Memory management using `free()`

## 🧠 Concepts Used

| Concept | Implementation |
|---|---|
| Structures | Product and Cart records |
| Singly Linked List | Dynamic inventory management |
| Pointers | Node traversal and memory access |
| Dynamic Memory Allocation | `malloc()` |
| Memory Deallocation | `free()` |
| Linear Search | Search products by ID |
| Bubble Sort | Sort products by price |
| Arrays | Shopping cart |
| Functions | Modular program design |
| Loops | Menu and list traversal |
| Switch Case | Menu-driven operations |
| String Handling | `strcpy()` and product names |

## 🛠️ Technologies Used

- **Language:** C
- **Compiler:** GCC
- **Editor:** Visual Studio Code
- **Environment:** Linux / WSL Ubuntu

## 📂 Project Structure

```text
Smart-Supermarket-System/
│
├── supermarket.c
└── README.md
```

## ⚙️ How to Run the Project

### 1. Clone the repository

```bash
git clone YOUR_GITHUB_REPOSITORY_URL
```

### 2. Open the project folder

```bash
cd Smart-Supermarket-System
```

### 3. Compile the program

```bash
gcc supermarket.c -o supermarket
```

### 4. Run the program

```bash
./supermarket
```

## 📋 Main Menu

```text
====================================
     SMART SUPERMARKET SYSTEM
====================================
1. Add Product
2. Add Multiple Products
3. Display Inventory
4. Search Product
5. Update Product
6. Delete Product
7. Sort Products By Price
8. Add To Cart
9. View Cart
10. Generate Bill
0. Exit
------------------------------------
Enter Choice:
```

## 🧾 Sample Billing Calculation

Example:

| Description | Amount |
|---|---:|
| Subtotal | ₹1000.00 |
| GST (5%) | ₹50.00 |
| **Grand Total** | **₹1050.00** |

After successful checkout, the purchased quantities are automatically deducted from the available inventory stock.

## ⏱️ Time Complexity

| Operation | Complexity |
|---|---|
| Product Search | O(n) |
| Display Inventory | O(n) |
| Add Product | O(n) |
| Delete Product | O(n) |
| Update Product | O(n) |
| Bubble Sort | O(n²) |

## 🚀 Future Improvements

- Permanent data storage using file handling
- Database connectivity
- Admin login and authentication
- Customer management
- Discount and coupon management
- Improved input validation
- Graphical user interface

## 🎯 Learning Outcomes

Through this project, I learned how to:

- Implement linked lists in C.
- Work with pointers and structures.
- Perform insertion, deletion, searching, and sorting.
- Manage memory dynamically.
- Develop a menu-driven application.
- Apply DSA concepts to a real-world problem.

## 👨‍💻 Author

**Naman Mehra**

B.Tech CSE Student

GitHub: [Add your GitHub Profile Link](https://github.com/)

---

⭐ If you find this project useful, consider giving it a star!
