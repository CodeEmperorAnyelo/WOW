#pragma once

#include "../pathfinding/node.h"
#include "../inventory/inventory_manager.h"
#include <vector>
#include <memory>
#include <chrono>
#include <random>

namespace farming {

enum class FarmState {
    IDLE,
    TRAVELING,
    FARMING,
    RETURNING,
    SELLING
};

class FarmManager {
public:
    FarmManager();
    
    // Inicializa las rutas de granja con nodos
    void initializeFarmRoutes(const std::vector<std::shared_ptr<pathfinding::Node>>& nodes);
    
    // Ejecuta un ciclo de granja
    void executeFarmCycle();
    
    // Obtiene el estado actual
    FarmState getState() const { return current_state_; }
    
    // Simula el farming en un nodo
    void farmAtNode(std::shared_ptr<pathfinding::Node> node);
    
    // Calcula la ruta óptima para visitar todos los nodos
    std::vector<pathfinding::Point> calculateOptimalRoute();
    
    // Verifica si el inventario está lleno
    bool isInventoryFull() const;
    
private:
    FarmState current_state_;
    std::vector<std::shared_ptr<pathfinding::Node>> farm_nodes_;
    std::shared_ptr<pathfinding::Node> current_node_;
    size_t current_node_index_;
    std::shared_ptr<inventory::InventoryManager> inventory_;
    
    std::mt19937 random_generator_;
    std::uniform_int_distribution<int> delay_distribution_;
    
    // Simula un delay aleatorio para comportamiento natural
    void randomDelay(int min_ms, int max_ms);
    
    // Cambia el estado del farm manager
    void setState(FarmState new_state);
};

} // namespace farming

