#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <sstream>
#include <limits>
using namespace std;

class Order {
public:
    int id;
    string name, phone, status;
    int shirt, tshirt, jeans, trousers, bedsheet;
    int total;
    int paid;

    void calculateBill() {
        total = shirt * 15 + tshirt * 12 +
                jeans * 25 + trousers * 20 +
                bedsheet * 40;
    }

    void display() const {
        cout << "\nOrder ID: " << id;
        cout << "\nCustomer: " << name;
        cout << "\nPhone: " << phone;
        cout << "\nShirts: " << shirt;
        cout << "\nT-Shirts: " << tshirt;
        cout << "\nJeans: " << jeans;
        cout << "\nTrousers: " << trousers;
        cout << "\nBedsheets: " << bedsheet;
        cout << "\nTotal Bill: Rs. " << total;
        cout << "\nPaid: Rs. " << paid;
        cout << "\nPending: Rs. " << total - paid;
        cout << "\nStatus: " << status << '\n';
    }
};

class LaundrySystem {
private:
    vector<Order> orders;
    const string filename = "laundry.txt";

    int getNumber(const string& message) {
        int n;
        while (true) {
            cout << message;
            if (cin >> n && n >= 0) {
                cin.ignore(numeric_limits<streamsize>::max(), '\n');
                return n;
            }

            cout << "Please enter a valid non-negative number.\n";
            cin.clear();
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
        }
    }

    Order* findOrder(int id) {
        for (auto& order : orders) {
            if (order.id == id) {
                return &order;
            }
        }
        return nullptr;
    }

    void saveData() const {
        ofstream file(filename);
        if (!file) {
            cout << "Error: Could not save data to " << filename << ".\n";
            return;
        }

        for (const auto& order : orders) {
            file << order.id << '|'
                 << order.name << '|'
                 << order.phone << '|'
                 << order.shirt << '|'
                 << order.tshirt << '|'
                 << order.jeans << '|'
                 << order.trousers << '|'
                 << order.bedsheet << '|'
                 << order.total << '|'
                 << order.paid << '|'
                 << order.status << '\n';
        }
    }

    void loadData() {
        ifstream file(filename);
        if (!file) {
            return; // First run: the data file will be created when an order is saved.
        }

        string line;
        while (getline(file, line)) {
            stringstream ss(line);
            string field;
            Order order;

            try {
                if (!getline(ss, field, '|')) continue;
                order.id = stoi(field);

                if (!getline(ss, order.name, '|')) continue;
                if (!getline(ss, order.phone, '|')) continue;

                if (!getline(ss, field, '|')) continue;
                order.shirt = stoi(field);

                if (!getline(ss, field, '|')) continue;
                order.tshirt = stoi(field);

                if (!getline(ss, field, '|')) continue;
                order.jeans = stoi(field);

                if (!getline(ss, field, '|')) continue;
                order.trousers = stoi(field);

                if (!getline(ss, field, '|')) continue;
                order.bedsheet = stoi(field);

                if (!getline(ss, field, '|')) continue;
                order.total = stoi(field);

                if (!getline(ss, field, '|')) continue;
                order.paid = stoi(field);

                if (!getline(ss, order.status)) continue;

                if (order.id > 0 && order.total >= 0 &&
                    order.paid >= 0 && order.paid <= order.total) {
                    orders.push_back(order);
                }
            } catch (const exception&) {
                cout << "Skipping an invalid saved record.\n";
            }
        }
    }

public:
    LaundrySystem() {
        loadData();
    }

    void addOrder() {
        Order order{};

        int maxID = 0;
        for (const auto& existing : orders) {
            if (existing.id > maxID) {
                maxID = existing.id;
            }
        }
        order.id = maxID + 1;

        cout << "\n--- ADD NEW ORDER ---\n";

        cout << "Enter customer name: ";
        getline(cin, order.name);

        cout << "Enter phone number: ";
        getline(cin, order.phone);

        cout << "\nEnter clothes quantity:\n";
        order.shirt = getNumber("Shirts (Rs. 15 each): ");
        order.tshirt = getNumber("T-Shirts (Rs. 12 each): ");
        order.jeans = getNumber("Jeans (Rs. 25 each): ");
        order.trousers = getNumber("Trousers (Rs. 20 each): ");
        order.bedsheet = getNumber("Bedsheets (Rs. 40 each): ");

        if (order.shirt + order.tshirt + order.jeans +
            order.trousers + order.bedsheet == 0) {
            cout << "Please add at least one item. Order not created.\n";
            return;
        }

        order.calculateBill();
        order.status = "Received";

        cout << "\nTotal Bill: Rs. " << order.total << '\n';
        order.paid = getNumber("Enter amount paid: ");

        while (order.paid > order.total) {
            cout << "Payment cannot exceed the total bill.\n";
            order.paid = getNumber("Enter amount paid again: ");
        }

        orders.push_back(order);
        saveData();

        cout << "\nOrder added successfully!";
        cout << "\nYour Order ID is: " << order.id << '\n';
        cout << "\n--- CUSTOMER BILL ---\n";
        order.display();
    }

    void viewOrders() const {
        cout << "\n--- ALL LAUNDRY ORDERS ---\n";

        if (orders.empty()) {
            cout << "No orders found.\n";
            return;
        }

        for (const auto& order : orders) {
            cout << "\n------------------------";
            order.display();
        }
    }

    void searchOrder() {
        int id = getNumber("\nEnter Order ID: ");
        Order* order = findOrder(id);

        if (order != nullptr) {
            cout << "\n--- ORDER DETAILS ---\n";
            order->display();
        } else {
            cout << "Order not found!\n";
        }
    }

    void updateStatus() {
        int id = getNumber("\nEnter Order ID: ");
        Order* order = findOrder(id);

        if (order == nullptr) {
            cout << "Order not found!\n";
            return;
        }

        cout << "\n1. Received";
        cout << "\n2. Washing";
        cout << "\n3. Ironing";
        cout << "\n4. Ready for Delivery";
        cout << "\n5. Delivered\n";

        int choice = getNumber("Choose new status: ");

        switch (choice) {
            case 1: order->status = "Received"; break;
            case 2: order->status = "Washing"; break;
            case 3: order->status = "Ironing"; break;
            case 4: order->status = "Ready for Delivery"; break;
            case 5: order->status = "Delivered"; break;
            default:
                cout << "Invalid choice!\n";
                return;
        }

        saveData();
        cout << "Order status updated successfully!\n";
    }

    void updatePayment() {
        int id = getNumber("\nEnter Order ID: ");
        Order* order = findOrder(id);

        if (order == nullptr) {
            cout << "Order not found!\n";
            return;
        }

        cout << "Total Bill: Rs. " << order->total;
        cout << "\nAlready Paid: Rs. " << order->paid;
        cout << "\nPending: Rs. " << order->total - order->paid << '\n';

        int amount = getNumber("Enter additional payment: ");

        if (amount > order->total - order->paid) {
            cout << "Amount exceeds pending payment!\n";
            return;
        }

        order->paid += amount;
        saveData();

        cout << "Payment updated successfully!\n";
        cout << "Remaining Balance: Rs. "
             << order->total - order->paid << '\n';
    }

    void generateBill() {
        int id = getNumber("\nEnter Order ID: ");
        Order* order = findOrder(id);

        if (order == nullptr) {
            cout << "Order not found!\n";
            return;
        }

        cout << "\n========== LAUNDRY BILL ==========\n";
        order->display();
        cout << "==================================\n";
    }

    void menu() {
        int choice;

        do {
            cout << "\n\n================================";
            cout << "\n     LAUNDRY MANAGEMENT SYSTEM";
            cout << "\n================================";
            cout << "\n1. Add New Order";
            cout << "\n2. View All Orders";
            cout << "\n3. Search Order";
            cout << "\n4. Update Order Status";
            cout << "\n5. Update Payment";
            cout << "\n6. Generate Bill";
            cout << "\n7. Exit";
            cout << "\n================================\n";

            choice = getNumber("Enter your choice: ");

            switch (choice) {
                case 1: addOrder(); break;
                case 2: viewOrders(); break;
                case 3: searchOrder(); break;
                case 4: updateStatus(); break;
                case 5: updatePayment(); break;
                case 6: generateBill(); break;
                case 7:
                    saveData();
                    cout << "Thank you for using our system!\n";
                    break;
                default:
                    cout << "Invalid choice! Try again.\n";
            }
        } while (choice != 7);
    }
};

int main() {
    LaundrySystem system;
    system.menu();
    return 0;
}
