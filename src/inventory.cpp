#include "inventory.h"
#include <iostream>
#include <iomanip>
#include <fstream>
#include <algorithm>

Inventory::Inventory() : nextId(1) {}

void Inventory::addItem(const std::string& name, int quantity, double price) {
    Item newItem{nextId++, name, quantity, price};
    items.push_back(newItem);
    std::cout << "Item added successfully! ID: " << newItem.id << std::endl;
}

void Inventory::removeItem(int id) {
    auto it = std::remove_if(items.begin(), items.end(),
        [id](const Item& item) { return item.id == id; });
    
    if (it != items.end()) {
        items.erase(it, items.end());
        std::cout << "Item removed successfully!" << std::endl;
    } else {
        std::cout << "Item not found!" << std::endl;
    }
}

void Inventory::updateItem(int id, int quantity, double price) {
    for (auto& item : items) {
        if (item.id == id) {
            item.quantity = quantity;
            item.price = price;
            std::cout << "Item updated successfully!" << std::endl;
            return;
        }
    }
    std::cout << "Item not found!" << std::endl;
}

void Inventory::displayAll() const {
    if (items.empty()) {
        std::cout << "Inventory is empty!" << std::endl;
        return;
    }

    std::cout << "\n=== Inventory ===" << std::endl;
    std::cout << std::left << std::setw(8) << "ID" 
              << std::setw(20) << "Name" 
              << std::setw(10) << "Quantity" 
              << std::setw(10) << "Price" << std::endl;
    std::cout << "--------------------------------------------------" << std::endl;
    
    for (const auto& item : items) {
        std::cout << std::left << std::setw(8) << item.id
                  << std::setw(20) << item.name
                  << std::setw(10) << item.quantity
                  << std::setw(10) << std::fixed << std::setprecision(2) << item.price << std::endl;
    }
}

void Inventory::searchItem(const std::string& name) const {
    bool found = false;
    for (const auto& item : items) {
        if (item.name.find(name) != std::string::npos) {
            if (!found) {
                std::cout << "\n=== Search Results ===" << std::endl;
                std::cout << std::left << std::setw(8) << "ID" 
                          << std::setw(20) << "Name" 
                          << std::setw(10) << "Quantity" 
                          << std::setw(10) << "Price" << std::endl;
                found = true;
            }
            std::cout << std::left << std::setw(8) << item.id
                      << std::setw(20) << item.name
                      << std::setw(10) << item.quantity
                      << std::setw(10) << std::fixed << std::setprecision(2) << item.price << std::endl;
        }
    }
    if (!found) {
        std::cout << "No items found with name: " << name << std::endl;
    }
}

void Inventory::saveToFile(const std::string& filename) const {
    std::ofstream file(filename);
    if (file.is_open()) {
        for (const auto& item : items) {
            file << item.id << "," << item.name << "," << item.quantity << "," << item.price << "\n";
        }
        file.close();
    }
}

void Inventory::loadFromFile(const std::string& filename) {
    std::ifstream file(filename);
    if (file.is_open()) {
        items.clear();
        std::string line;
        while (std::getline(file, line)) {
            Item item;
            size_t pos1 = line.find(',');
            size_t pos2 = line.find(',', pos1 + 1);
            size_t pos3 = line.find(',', pos2 + 1);
            
            item.id = std::stoi(line.substr(0, pos1));
            item.name = line.substr(pos1 + 1, pos2 - pos1 - 1);
            item.quantity = std::stoi(line.substr(pos2 + 1, pos3 - pos2 - 1));
            item.price = std::stod(line.substr(pos3 + 1));
            
            items.push_back(item);
            if (item.id >= nextId) nextId = item.id + 1;
        }
        file.close();
    }
}