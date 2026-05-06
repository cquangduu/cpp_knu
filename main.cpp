#include <iostream>
#include <vector>
#include <string>
#include <fstream>

using namespace std;

// Structure for Purchase Info (Menu 6)
struct PurchaseInfo {
    string accessLog;
    string itemList;
    string purchaseDate;
    string notes;
};

// Customer Class (Menu 5 & 6)
class Customer {
public:
    string name;
    string address;
    string phone;
    string features;
    PurchaseInfo pInfo;

    Customer(string n, string a, string p, string f)
        : name(n), address(a), phone(p), features(f) {
    }
};

class CustomerManager {
private:
    vector<Customer> customers;
    const string fileName = "customers.txt";

public:
    // 1. Register New Customer
    void addCustomer() {
        string n, a, p, f;
        cout << "\n--- Register New Customer ---\n";
        cout << "Name: "; cin >> n;
        cout << "Address: "; cin.ignore(); getline(cin, a);
        cout << "Phone: "; cin >> p;
        cout << "Features: "; cin.ignore(); getline(cin, f);

        customers.emplace_back(n, a, p, f);
        cout << "Customer registered successfully!\n";
    }

    // 2. Delete Customer
    void deleteCustomer() {
        string name;
        cout << "Enter name to delete: "; cin >> name;
        for (auto it = customers.begin(); it != customers.end(); ++it) {
            if (it->name == name) {
                customers.erase(it);
                cout << "Customer deleted.\n";
                return;
            }
        }
        cout << "Customer not found.\n";
    }

    // 3. View Detailed Info
    void viewDetail() {
        string name;
        cout << "Enter name to view: "; cin >> name;
        for (const auto& c : customers) {
            if (c.name == name) {
                cout << "\n[Basic Info] Name: " << c.name << ", Address: " << c.address
                    << ", Phone: " << c.phone << ", Features: " << c.features << endl;
                cout << "[Purchase Info] Date: " << c.pInfo.purchaseDate << ", Items: " << c.pInfo.itemList << endl;
                return;
            }
        }
        cout << "Not found.\n";
    }

    // 4. View All Customers
    void listAll() {
        cout << "\n--- Customer List ---\n";
        for (const auto& c : customers) {
            cout << "Name: " << c.name << " | Phone: " << c.phone << endl;
        }
    }

    // 7. Additional Service (Example: Sales Management/LLM Placeholder)
    void additionalService() {
        cout << "\n--- AI & Sales Service ---\n";
        cout << "Current Total Customers: " << customers.size() << endl;
        cout << "AI Insight: Your customer base is growing. Consider a loyalty program!\n";
    }

    // File Saving
    void saveToFile() {
        ofstream outFile(fileName);
        for (const auto& c : customers) {
            outFile << c.name << "," << c.phone << "," << c.address << endl;
        }
        outFile.close();
        cout << "Data saved to " << fileName << endl;
    }
};

int main() {
    CustomerManager manager;
    int choice;

    while (true) {
        cout << "\n======= CUSTOMER MENU =======\n";
        cout << "1. Register Customer\n2. Delete Customer\n3. View Details\n4. List All\n";
        cout << "5. Basic Info (Logic integrated in 1&3)\n6. Purchase Info\n";
        cout << "7. Additional Services (AI/Sales)\n8. Exit & Save\n";
        cout << "Select option: ";
        cin >> choice;

        if (choice == 8) {
            manager.saveToFile();
            cout << "Exiting program...\n";
            break;
        }

        switch (choice) {
        case 1: manager.addCustomer(); break;
        case 2: manager.deleteCustomer(); break;
        case 3: manager.viewDetail(); break;
        case 4: manager.listAll(); break;
        case 7: manager.additionalService(); break;
        default: cout << "Invalid choice.\n";
        }
    }
    return 0;
}