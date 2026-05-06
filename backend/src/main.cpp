#include <iostream>
#include <vector>
#include <string>
#include <fstream>
#include <ctime>
#include <iomanip>

#include <map>

using namespace std;

// ==========================================
// NOTIFICATION MODULE
// ==========================================
class Notification {
public:
    static void sendSMS(string phone, string message) {
        cout << "\n[SMS -> " << phone << "] " << message << "\n";
    }
    static void sendEmail(string email, string message) {
        cout << "\n[EMAIL -> " << email << "] " << message << "\n";
    }
    static void showPopup(string message) {
        cout << "\n*** POPUP: " << message << " ***\n";
    }
};

// ==========================================
// BANK INTEGRATION MODULE
// ==========================================
class Bank {
public:
    static bool verifyPayment(double amount) {
        cout << "Connecting to Bank Secure Server";
        for (int i = 0; i < 3; i++) {
            cout << ".";

        }
        cout << endl;
        
        // Simulate fraud detection & limit check
        if (amount > 100000) {
            cout << "Bank: Transaction exceeds limit or flagged as fraudulent.\n";
            return false;
        }
        cout << "Bank: Payment verified and authorized.\n";
        return true;
    }
};

// ==========================================
// ENCAPSULATION: CUSTOMER CLASS
// ==========================================
class Customer {
private:
    string customerId;
    string name;
    string email;
    string phone;
    string password;
    double walletBalance;

public:
    Customer() {}
    Customer(string id, string n, string e, string ph, string pass, double bal = 5000.0) {
        customerId = id;
        name = n;
        email = e;
        phone = ph;
        password = pass;
        walletBalance = bal;
    }

    // Getters
    string getId() const { return customerId; }
    string getName() const { return name; }
    string getEmail() const { return email; }
    string getPhone() const { return phone; }
    double getWalletBalance() const { return walletBalance; }
    
    // Auth & Actions
    bool verifyPassword(string p) { return password == p; }
    
    void deductWallet(double amt) {
        if (walletBalance >= amt) walletBalance -= amt;
    }
    void addWallet(double amt) { walletBalance += amt; }
};

// ==========================================
// ABSTRACTION & POLYMORPHISM: PAYMENT CLASSES
// ==========================================
class Payment {
protected:
    double amount;
    string transactionId;
    string status;

    string generateTxnId() {
        return "TXN" + to_string(time(0)) + to_string(rand() % 1000);
    }

public:
    Payment(double amt) : amount(amt), status("Pending") {
        transactionId = generateTxnId();
    }
    virtual ~Payment() {}
    
    // Pure virtual function -> Abstraction
    virtual bool processPayment() = 0;
    
    string getTransactionId() const { return transactionId; }
    double getAmount() const { return amount; }
    string getStatus() const { return status; }
};

// Inheritance: Card Payment
class CardPayment : public Payment {
private:
    string cardNumber;
    string cvv;
    string expiry;

public:
    CardPayment(double amt, string card, string c, string exp) 
        : Payment(amt), cardNumber(card), cvv(c), expiry(exp) {}

    bool processPayment() override {
        cout << "\n[Card Payment] Processing...\n";
        cout << "Validating Card Details...\n";


        if (cardNumber.length() == 16 && cvv.length() == 3) {
            bool bankSuccess = Bank::verifyPayment(amount);
            if (bankSuccess) {
                status = "Success";
                return true;
            }
        } else {
            cout << "Invalid Card Details.\n";
        }
        status = "Failed";
        return false;
    }
};

// Inheritance: UPI Payment
class UPIPayment : public Payment {
private:
    string upiId;
    string upiPin;

public:
    UPIPayment(double amt, string upi, string pin) 
        : Payment(amt), upiId(upi), upiPin(pin) {}

    bool processPayment() override {
        cout << "\n[UPI Payment] Processing for " << upiId << "...\n";
        cout << "Verifying UPI PIN...\n";

        
        bool bankSuccess = Bank::verifyPayment(amount);
        if (bankSuccess) {
            status = "Success";
            return true;
        }
        status = "Failed";
        return false;
    }
};

// Inheritance: Wallet Payment
class WalletPayment : public Payment {
private:
    Customer* customer;

public:
    WalletPayment(double amt, Customer* cust) 
        : Payment(amt), customer(cust) {}

    bool processPayment() override {
        cout << "\n[Wallet Payment] Processing...\n";
        if (customer->getWalletBalance() >= amount) {
            customer->deductWallet(amount);
            status = "Success";
            return true;
        } else {
            cout << "Insufficient Wallet Balance!\n";
            status = "Failed";
            return false;
        }
    }
};

// ==========================================
// TRANSACTION MANAGEMENT MODULE
// ==========================================
class Transaction {
private:
    string transactionId;
    string customerId;
    double amount;
    string method;
    string status;
    string date;

public:
    Transaction(string tid, string cid, double amt, string mthd, string stat) 
        : transactionId(tid), customerId(cid), amount(amt), method(mthd), status(stat) {
        time_t now = time(0);
        char* dt = ctime(&now);
        date = string(dt);
        if(!date.empty() && date.back() == '\n') date.pop_back(); // remove newline
    }

    void displayReceipt() {
        cout << "\n======================================================\n";
        cout << "                 PAYMENT RECEIPT                      \n";
        cout << "======================================================\n";
        cout << "Transaction ID : " << transactionId << "\n";
        cout << "Date           : " << date << "\n";
        cout << "Customer ID    : " << customerId << "\n";
        cout << "Amount         : INR " << fixed << setprecision(2) << amount << "\n";
        cout << "Payment Method : " << method << "\n";
        cout << "Status         : " << status << "\n";
        cout << "======================================================\n";
    }

    void saveToFile() {
        ofstream file("../data/transactions.txt", ios::app);
        if (file.is_open()) {
            file << transactionId << "," << customerId << "," << amount << "," 
                 << method << "," << status << "," << date << "\n";
            file.close();
        }
    }
};

// ==========================================
// ADMIN MODULE
// ==========================================
class Admin {
private:
    string adminUser = "admin";
    string adminPass = "admin123";

public:
    bool login(string u, string p) {
        return (adminUser == u && adminPass == p);
    }

    void viewAllTransactions() {
        cout << "\n--- ALL TRANSACTIONS (Admin Dashboard) ---\n";
        ifstream file("../data/transactions.txt");
        string line;
        bool found = false;
        if (file.is_open()) {
            while (getline(file, line)) {
                found = true;
                cout << line << "\n";
            }
            file.close();
        } 
        if (!found) {
            cout << "No transactions found.\n";
        }
    }
};

// ==========================================
// SIMULATION FLOW (MAIN MENU)
// ==========================================
int main() {
    srand(time(0));
    map<string, Customer> db;
    
    // Sample Data
    db["CUST001"] = Customer("CUST001", "John Doe", "john@example.com", "9876543210", "pass123", 10000.0);
    
    Admin admin;
    Customer* loggedInUser = nullptr;

    while (true) {
        cout << "\n============================================\n";
        cout << "       ONLINE PAYMENT GATEWAY SYSTEM        \n";
        cout << "============================================\n";
        cout << "1. Login (User)\n";
        cout << "2. Register (User)\n";
        cout << "3. Admin Login\n";
        cout << "4. Exit\n";
        cout << "Select Option: ";
        int choice;
        cin >> choice;

        if (choice == 1) {
            string id, pass;
            cout << "Enter Customer ID: "; cin >> id;
            cout << "Enter Password: "; cin >> pass;

            if (db.count(id) && db[id].verifyPassword(pass)) {
                loggedInUser = &db[id];
                cout << "Login Successful! Welcome, " << loggedInUser->getName() << "\n";
                
                // USER DASHBOARD LOOP
                bool userSession = true;
                while (userSession) {
                    cout << "\n--- USER DASHBOARD ---\n";
                    cout << "Wallet Balance: INR " << fixed << setprecision(2) << loggedInUser->getWalletBalance() << "\n";
                    cout << "1. Make Payment\n";
                    cout << "2. View Wallet\n";
                    cout << "3. Logout\n";
                    cout << "Select Option: ";
                    int userChoice; cin >> userChoice;

                    if (userChoice == 1) {
                        double amt;
                        cout << "\nEnter Amount to Pay: INR "; cin >> amt;
                        
                        cout << "\nSelect Payment Method:\n";
                        cout << "1. Credit/Debit Card\n";
                        cout << "2. UPI\n";
                        cout << "3. Wallet\n";
                        cout << "Choice: ";
                        int payChoice; cin >> payChoice;

                        Payment* p = nullptr;
                        string methodStr;

                        if (payChoice == 1) {
                            string card, cvv, exp;
                            cout << "Enter 16-digit Card Number: "; cin >> card;
                            cout << "Enter 3-digit CVV: "; cin >> cvv;
                            cout << "Enter Expiry (MM/YY): "; cin >> exp;
                            p = new CardPayment(amt, card, cvv, exp);
                            methodStr = "Card";
                        } else if (payChoice == 2) {
                            string upi, pin;
                            cout << "Enter UPI ID (e.g. name@bank): "; cin >> upi;
                            cout << "Enter UPI PIN: "; cin >> pin;
                            p = new UPIPayment(amt, upi, pin);
                            methodStr = "UPI";
                        } else if (payChoice == 3) {
                            p = new WalletPayment(amt, loggedInUser);
                            methodStr = "Wallet";
                        } else {
                            cout << "Invalid Choice.\n";
                            continue;
                        }

                        // Polymorphism in action
                        Notification::showPopup("Initiating Payment...");
                        bool success = p->processPayment();

                        if (success) {
                            Notification::sendSMS(loggedInUser->getPhone(), "Payment of INR " + to_string(amt) + " successful.");
                            Notification::sendEmail(loggedInUser->getEmail(), "Your payment receipt is attached.");
                        } else {
                            Notification::sendSMS(loggedInUser->getPhone(), "Payment of INR " + to_string(amt) + " failed. Try again.");
                        }

                        Transaction txn(p->getTransactionId(), loggedInUser->getId(), amt, methodStr, p->getStatus());
                        txn.displayReceipt();
                        txn.saveToFile();

                        delete p; // Free memory
                    } else if (userChoice == 2) {
                        cout << "Current Wallet Balance: INR " << fixed << setprecision(2) << loggedInUser->getWalletBalance() << "\n";
                    } else {
                        loggedInUser = nullptr;
                        userSession = false;
                        cout << "Logged Out.\n";
                    }
                }
            } else {
                cout << "Invalid ID or Password!\n";
            }
        } else if (choice == 2) {
            string id, n, e, ph, p;
            cout << "Enter New Customer ID: "; cin >> id;
            cout << "Enter Name: "; cin >> ws; getline(cin, n);
            cout << "Enter Email: "; cin >> e;
            cout << "Enter Phone: "; cin >> ph;
            cout << "Enter Password: "; cin >> p;
            
            db[id] = Customer(id, n, e, ph, p);
            cout << "Registration Successful! You can now login.\n";
        } else if (choice == 3) {
            string u, p;
            cout << "Admin Username: "; cin >> u;
            cout << "Admin Password: "; cin >> p;
            if (admin.login(u, p)) {
                cout << "Admin Login Successful!\n";
                bool adminSession = true;
                while (adminSession) {
                    cout << "\n--- ADMIN DASHBOARD ---\n";
                    cout << "1. View All Transactions\n";
                    cout << "2. Logout\n";
                    cout << "Choice: ";
                    int ac; cin >> ac;
                    if (ac == 1) {
                        admin.viewAllTransactions();
                    } else {
                        adminSession = false;
                    }
                }
            } else {
                cout << "Invalid Admin Credentials.\n";
            }
        } else {
            cout << "Exiting System... Thank you!\n";
            break;
        }
    }
    return 0;
}
