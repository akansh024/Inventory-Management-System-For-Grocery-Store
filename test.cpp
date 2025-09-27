#include <iostream>
#include <string>
using namespace std;

const int MAX_ITEMS = 100;

struct InventoryItem {
    int itemID;
    string itemName;
    int quantity;
    float price;
};

class GroceryInventory {
private:
    InventoryItem items[MAX_ITEMS];
    int itemCount;

public:
    GroceryInventory() {
        itemCount = 0;
    }

    void insertItem(int id, string name, int qty, float price) {
        if (itemCount >= MAX_ITEMS) {
            cout << "Inventory is full!" << endl;
            return;
        }

        for (int i = 0; i < itemCount; i++) {
            if (items[i].itemID == id) {
                cout << "Item ID already exists!" << endl;
                return;
            }
        }

        items[itemCount].itemID = id;
        items[itemCount].itemName = name;
        items[itemCount].quantity = qty;
        items[itemCount].price = price;
        itemCount++;

        cout << "Item added successfully!" << endl;
    }

    void deleteItem(int id) {
        int foundIndex = -1;

        for (int i = 0; i < itemCount; i++) {
            if (items[i].itemID == id) {
                foundIndex = i;
                break;
            }
        }

        if (foundIndex == -1) {
            cout << "Item not found!" << endl;
            return;
        }

        for (int i = foundIndex; i < itemCount - 1; i++) {
            items[i] = items[i + 1];
        }

        itemCount--;
        cout << "Item deleted successfully!" << endl;
    }

    void searchByID(int id) {
        for (int i = 0; i < itemCount; i++) {
            if (items[i].itemID == id) {
                displayItem(items[i]);
                return;
            }
        }
        cout << "Item not found!" << endl;
    }

    void searchByName(string name) {
        bool found = false;
        for (int i = 0; i < itemCount; i++) {
            if (items[i].itemName == name) {
                displayItem(items[i]);
                found = true;
            }
        }
        if (!found) {
            cout << "Item not found!" << endl;
        }
    }

    void displayAllItems() {
        if (itemCount == 0) {
            cout << "No items in inventory!" << endl;
            return;
        }

        cout << "\n=== ALL ITEMS IN INVENTORY ===" << endl;
        for (int i = 0; i < itemCount; i++) {
            cout << "Index " << i << ": ";
            displayItem(items[i]);
        }
    }

    void displayLowStock() {
        cout << "\n=== LOW STOCK ITEMS (Quantity < 20) ===" << endl;
        bool found = false;
        
        for (int i = 0; i < itemCount; i++) {
            if (items[i].quantity < 20) {
                displayItem(items[i]);
                found = true;
            }
        }

        if (!found) {
            cout << "No low stock items!" << endl;
        }
    }

    void restockItem(int id, int additionalQty) {
        for (int i = 0; i < itemCount; i++) {
            if (items[i].itemID == id) {
                items[i].quantity += additionalQty;
                cout << "Restocked successfully! New quantity: " << items[i].quantity << endl;
                return;
            }
        }
        cout << "Item not found!" << endl;
    }

    void displayTotalValue() {
        float total = 0;
        for (int i = 0; i < itemCount; i++) {
            total += items[i].quantity * items[i].price;
        }
        cout << "Total inventory value: ₹" << total << endl;
    }

private:
    void displayItem(InventoryItem item) {
        cout << "ID: " << item.itemID 
             << ", Name: " << item.itemName 
             << ", Qty: " << item.quantity 
             << ", Price: ₹" << item.price << endl;
    }
};

void displayMenu() {
    cout << "\n=== GROCERY STORE INVENTORY SYSTEM ===" << endl;
    cout << "Name: Akansh Pandey" << endl;
    cout << "Roll Number: 2401830006" << endl;
    cout << "Course: B.Sc(Hons) Cybersecurity" << endl;
    cout << "=======================================" << endl;
    cout << "1. Add New Item" << endl;
    cout << "2. Delete Item" << endl;
    cout << "3. Search by ID" << endl;
    cout << "4. Search by Name" << endl;
    cout << "5. Display All Items" << endl;
    cout << "6. Display Low Stock Items" << endl;
    cout << "7. Restock Item" << endl;
    cout << "8. Display Total Inventory Value" << endl;
    cout << "9. Exit" << endl;
    cout << "Choose an option (1-9): ";
}

int main() {
    GroceryInventory inventory;
    int choice, id, quantity;
    string name;
    float price;

    inventory.insertItem(101, "Apples", 50, 80.50);
    inventory.insertItem(102, "Bananas", 15, 40.25);
    inventory.insertItem(103, "Milk", 8, 60.00);
    inventory.insertItem(104, "Bread", 25, 35.75);
    inventory.insertItem(105, "Rice", 100, 55.90);

    while (true) {
        displayMenu();
        cin >> choice;

        switch (choice) {
            case 1:
                cout << "Enter Item ID: ";
                cin >> id;
                cout << "Enter Item Name: ";
                cin.ignore();
                getline(cin, name);
                cout << "Enter Quantity: ";
                cin >> quantity;
                cout << "Enter Price (₹): ";
                cin >> price;
                inventory.insertItem(id, name, quantity, price);
                break;

            case 2:
                cout << "Enter Item ID to delete: ";
                cin >> id;
                inventory.deleteItem(id);
                break;

            case 3:
                cout << "Enter Item ID to search: ";
                cin >> id;
                inventory.searchByID(id);
                break;

            case 4:
                cout << "Enter Item Name to search: ";
                cin.ignore();
                getline(cin, name);
                inventory.searchByName(name);
                break;

            case 5:
                inventory.displayAllItems();
                break;

            case 6:
                inventory.displayLowStock();
                break;

            case 7:
                cout << "Enter Item ID to restock: ";
                cin >> id;
                cout << "Enter additional quantity: ";
                cin >> quantity;
                inventory.restockItem(id, quantity);
                break;

            case 8:
                inventory.displayTotalValue();
                break;

            case 9:
                cout << "Thank you for using the system!" << endl;
                return 0;

            default:
                cout << "Invalid choice! Please try again." << endl;
        }
    }

    return 0;
}