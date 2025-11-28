#include <iostream>
#include <iomanip>
#include "inventory.h"

void displayMenu() {
    std::cout << "\n=== Inventory Management System ===" << std::endl;
    std::cout << "1. Add Item" << std::endl;
    std::cout << "2. Remove Item" << std::endl;
    std::cout << "3. Update Item" << std::endl;
    std::cout << "4. Display All Items" << std::endl;
    std::cout << "5. Search Item" << std::endl;
    std::cout << "6. Save to File" << std::endl;
    std::cout << "7. Load from File" << std::endl;
    std::cout << "8. Exit" << std::endl;
    std::cout << "Choose an option: ";
}

int main() {
    Inventory inventory;
    int choice;
    std::string filename = "inventory.txt";

    // Load existing inventory
    inventory.loadFromFile(filename);

    while (true) {
        displayMenu();
        std::cin >> choice;

        switch (choice) {
            case 1: {
                std::string name;
                int quantity;
                double price;
                
                std::cout << "Enter item name: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                std::cout << "Enter quantity: ";
                std::cin >> quantity;
                std::cout << "Enter price: ";
                std::cin >> price;
                
                inventory.addItem(name, quantity, price);
                break;
            }
            case 2: {
                int id;
                std::cout << "Enter item ID to remove: ";
                std::cin >> id;
                inventory.removeItem(id);
                break;
            }
            case 3: {
                int id, quantity;
                double price;
                std::cout << "Enter item ID to update: ";
                std::cin >> id;
                std::cout << "Enter new quantity: ";
                std::cin >> quantity;
                std::cout << "Enter new price: ";
                std::cin >> price;
                inventory.updateItem(id, quantity, price);
                break;
            }
            case 4:
                inventory.displayAll();
                break;
            case 5: {
                std::string name;
                std::cout << "Enter item name to search: ";
                std::cin.ignore();
                std::getline(std::cin, name);
                inventory.searchItem(name);
                break;
            }
            case 6:
                inventory.saveToFile(filename);
                std::cout << "Inventory saved to " << filename << std::endl;
                break;
            case 7:
                inventory.loadFromFile(filename);
                std::cout << "Inventory loaded from " << filename << std::endl;
                break;
            case 8:
                inventory.saveToFile(filename);
                std::cout << "Goodbye!" << std::endl;
                return 0;
            default:
                std::cout << "Invalid option!" << std::endl;
        }
    }

    return 0;
}