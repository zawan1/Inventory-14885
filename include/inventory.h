#ifndef INVENTORY_H
#define INVENTORY_H

#include <string>
#include <vector>

struct Item {
    int id;
    std::string name;
    int quantity;
    double price;
};

class Inventory {
private:
    std::vector<Item> items;
    int nextId;

public:
    Inventory();
    void addItem(const std::string& name, int quantity, double price);
    void removeItem(int id);
    void updateItem(int id, int quantity, double price);
    void displayAll() const;
    void searchItem(const std::string& name) const;
    void saveToFile(const std::string& filename) const;
    void loadFromFile(const std::string& filename);
};

#endif