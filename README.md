# ONLINE PAYMENT GATEWAY SYSTEM
**OOP Mini Project (C++) & Modern Web Frontend**

## Overview
This project simulates an Online Payment Gateway similar to Razorpay, Stripe, or Paytm. It features a complete **modern, dynamic UI** designed with HTML, Tailwind CSS, and Vanilla JS, alongside a **C++ backend** that handles all simulation logic, file handling, and tightly implements core Object-Oriented Programming principles.

---

## Architecture & UML Design Concept

### 1. Class Diagram (Core Classes)
- **Customer**: Encapsulates `id`, `name`, `password`, `walletBalance`. Contains methods `verifyPassword()`, `deductWallet()`.
- **Payment (Abstract Base)**: Contains pure virtual function `processPayment()`. Holds `transactionId`, `amount`, `status`.
- **CardPayment, UPIPayment, WalletPayment, NetBankingPayment**: Inherit from `Payment`. Override `processPayment()` to define specific payment verification behaviors.
- **Bank**: Simulates bank server verification (fraud check, bounds limits).
- **Transaction**: Manages record generation and file writing to `transactions.txt`.
- **Notification**: Utility class for simulating SMS/Email alerts.
- **Admin**: Views metrics and user transactions.

### 2. OOP Principles Implemented
- **Encapsulation**: Customer details are private. Data is accessed securely through getters and setters. Wallet balances are adjusted securely.
- **Abstraction**: `Payment` is an abstract class forcing all payment methods to implement the `processPayment()` interface without exposing the internal workings.
- **Inheritance**: `CardPayment` inherits the core properties (`amount`, `transactionId`) from `Payment`.
- **Polymorphism**: The system uses base pointers (`Payment* p`) to resolve the exact payment logic at runtime (`p->processPayment()`).

---

## Folder Structure
```
d:\ramibhaaiporject\
│
├── backend/
│   ├── data/
│   │   └── transactions.txt     <-- Flat file DB for C++ module
│   ├── src/
│   │   └── main.cpp             <-- Complete OOP C++ simulation logic
│
├── frontend/
│   ├── index.html               <-- Landing Page
│   ├── login.html               <-- Auth simulation
│   ├── dashboard.html           <-- User Panel
│   ├── payment.html             <-- Checkout Form
│   ├── success.html             <-- Receipt Page
│   ├── admin.html               <-- Analytics / Admin Dashboard
│   ├── assets/
│       ├── css/
│       └── js/
│
└── README.md
```

---

## How to Run the Project

### 1. Frontend (Website UI)
- Open `frontend/index.html` in any modern web browser.
- No local server required since Tailwind is loaded via CDN.
- Use `CUST001` and `pass123` to test the login UI.

### 2. Backend (C++ Simulation)
- Navigate to the `backend` directory in your terminal.
- Compile the C++ program:
  ```bash
  g++ src/main.cpp -o PayGate.exe
  ```
- Run the executable:
  ```bash
  .\PayGate.exe
  ```
- Follow the interactive console menu to:
  - Login as Customer (`CUST001` / `pass123`)
  - Make payments (Testing runtime polymorphism and Bank logic)
  - Admin login (`admin` / `admin123`) to view all saved transactions.

---

## Tech Stack
- **Frontend**: HTML5, Tailwind CSS (Glassmorphism, animations), JavaScript, Chart.js.
- **Backend**: C++11 (OOP, File Handling, `std::thread` delays for simulation).
