#pragma once

#include <vector>
#include <string>
#include <unordered_map>

namespace inventory {

struct Item {
    std::string name;
    int quantity;
    int value;
    int stack_size;
    
    Item(const std::string& name, int quantity = 1, int value = 0, int stack_size = 20)
        : name(name), quantity(quantity), value(value), stack_size(stack_size) {}
};

class InventoryManager {
public:
    InventoryManager(int max_slots = 20);
    
    // Añade un item al inventario
    bool addItem(const Item& item);
    
    // Remueve un item del inventario
    bool removeItem(const std::string& item_name, int quantity = 1);
    
    // Obtiene la cantidad de un item
    int getItemQuantity(const std::string& item_name) const;
    
    // Verifica si el inventario está lleno
    bool isFull() const;
    
    // Obtiene el número de slots usados
    int getUsedSlots() const { return static_cast<int>(items_.size()); }
    
    // Obtiene el número de slots disponibles
    int getAvailableSlots() const { return max_slots_ - getUsedSlots(); }
    
    // Limpia el inventario
    void clear();
    
    // Obtiene el valor total del inventario
    int getTotalValue() const;
    
    // Obtiene todos los items
    const std::vector<Item>& getItems() const { return items_; }
    
private:
    std::vector<Item> items_;
    int max_slots_;
    
    // Busca un item por nombre
    std::vector<Item>::iterator findItem(const std::string& item_name);
    std::vector<Item>::const_iterator findItem(const std::string& item_name) const;
};

} // namespace inventory

