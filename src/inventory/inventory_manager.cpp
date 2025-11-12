#include "inventory/inventory_manager.h"
#include <algorithm>

namespace inventory {

InventoryManager::InventoryManager(int max_slots)
    : max_slots_(max_slots) {
}

bool InventoryManager::addItem(const Item& item) {
    if (isFull() && getItemQuantity(item.name) == 0) {
        return false; // Inventario lleno y no hay espacio para nuevo tipo de item
    }
    
    // Buscar si ya existe el item
    auto it = findItem(item.name);
    
    if (it != items_.end()) {
        // Item existe, añadir cantidad
        int space_available = it->stack_size - it->quantity;
        if (space_available > 0) {
            int to_add = std::min(item.quantity, space_available);
            it->quantity += to_add;
            return true;
        }
    } else {
        // Nuevo item, verificar si hay espacio
        if (getUsedSlots() >= max_slots_) {
            return false;
        }
        items_.push_back(item);
        return true;
    }
    
    return false;
}

bool InventoryManager::removeItem(const std::string& item_name, int quantity) {
    auto it = findItem(item_name);
    
    if (it != items_.end()) {
        if (it->quantity >= quantity) {
            it->quantity -= quantity;
            if (it->quantity <= 0) {
                items_.erase(it);
            }
            return true;
        }
    }
    
    return false;
}

int InventoryManager::getItemQuantity(const std::string& item_name) const {
    auto it = findItem(item_name);
    if (it != items_.end()) {
        return it->quantity;
    }
    return 0;
}

bool InventoryManager::isFull() const {
    if (getUsedSlots() >= max_slots_) {
        return true;
    }
    
    // Verificar si todos los stacks están llenos
    for (const auto& item : items_) {
        if (item.quantity < item.stack_size) {
            return false;
        }
    }
    
    return getUsedSlots() >= max_slots_;
}

void InventoryManager::clear() {
    items_.clear();
}

int InventoryManager::getTotalValue() const {
    int total = 0;
    for (const auto& item : items_) {
        total += item.quantity * item.value;
    }
    return total;
}

std::vector<Item>::iterator InventoryManager::findItem(const std::string& item_name) {
    return std::find_if(items_.begin(), items_.end(),
        [&item_name](const Item& item) {
            return item.name == item_name;
        });
}

std::vector<Item>::const_iterator InventoryManager::findItem(const std::string& item_name) const {
    return std::find_if(items_.begin(), items_.end(),
        [&item_name](const Item& item) {
            return item.name == item_name;
        });
}

} // namespace inventory

