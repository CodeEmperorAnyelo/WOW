#include "farming/farm_manager.h"
#include "utils/logger.h"
#include "utils/random_delay.h"
#include <algorithm>
#include <limits>

namespace farming {

FarmManager::FarmManager()
    : current_state_(FarmState::IDLE),
      current_node_index_(0),
      inventory_(std::make_shared<inventory::InventoryManager>(20)),
      random_generator_(std::random_device{}()),
      delay_distribution_(100, 500) {
}

void FarmManager::initializeFarmRoutes(
    const std::vector<std::shared_ptr<pathfinding::Node>>& nodes) {
    farm_nodes_ = nodes;
    if (!farm_nodes_.empty()) {
        current_node_ = farm_nodes_[0];
        current_node_index_ = 0;
    }
}

void FarmManager::executeFarmCycle() {
    utils::Logger::getInstance().info("Iniciando ciclo de granja");
    
    if (farm_nodes_.empty()) {
        utils::Logger::getInstance().warning("No hay nodos de granja configurados");
        return;
    }
    
    setState(FarmState::TRAVELING);
    
    // Visitar cada nodo de granja
    for (size_t i = 0; i < farm_nodes_.size(); ++i) {
        if (isInventoryFull()) {
            utils::Logger::getInstance().info("Inventario lleno, deteniendo granja");
            setState(FarmState::RETURNING);
            break;
        }
        
        current_node_ = farm_nodes_[i];
        current_node_index_ = i;
        
        utils::Logger::getInstance().info("Viajando al nodo " + std::to_string(i));
        randomDelay(200, 800); // Simular tiempo de viaje
        
        setState(FarmState::FARMING);
        farmAtNode(current_node_);
        
        randomDelay(100, 300); // Pausa entre nodos
    }
    
    if (isInventoryFull()) {
        setState(FarmState::SELLING);
        utils::Logger::getInstance().info("Vendiendo items en casa de subastas");
        randomDelay(1000, 2000);
        inventory_->clear();
    }
    
    setState(FarmState::IDLE);
    utils::Logger::getInstance().info("Ciclo de granja completado");
}

void FarmManager::farmAtNode(std::shared_ptr<pathfinding::Node> node) {
    if (!node) {
        return;
    }
    
    utils::Logger::getInstance().info("Granjeando en nodo " + std::to_string(node->getId()));
    
    // Simular recolección de items
    int items_collected = delay_distribution_(random_generator_) % 5 + 1;
    
    for (int i = 0; i < items_collected; ++i) {
        if (isInventoryFull()) {
            break;
        }
        
        inventory::Item item("Ore", 1, 10, 20);
        if (inventory_->addItem(item)) {
            utils::Logger::getInstance().debug("Item recolectado: " + item.name);
        }
        
        randomDelay(500, 1500); // Delay entre recolecciones
    }
}

std::vector<pathfinding::Point> FarmManager::calculateOptimalRoute() {
    // Implementación simplificada: ordenar nodos por distancia
    // En una implementación real, esto usaría un algoritmo TSP
    
    if (farm_nodes_.size() <= 1) {
        if (!farm_nodes_.empty()) {
            return {farm_nodes_[0]->getPosition()};
        }
        return {};
    }
    
    std::vector<pathfinding::Point> route;
    
    // Ordenar nodos por distancia desde el primero (algoritmo greedy simple)
    std::vector<std::shared_ptr<pathfinding::Node>> sorted_nodes = {farm_nodes_[0]};
    std::vector<bool> visited(farm_nodes_.size(), false);
    visited[0] = true;
    
    pathfinding::Point current_pos = farm_nodes_[0]->getPosition();
    
    for (size_t i = 1; i < farm_nodes_.size(); ++i) {
        float min_distance = std::numeric_limits<float>::max();
        size_t nearest_index = 0;
        
        for (size_t j = 0; j < farm_nodes_.size(); ++j) {
            if (!visited[j]) {
                float dist = current_pos.distance(farm_nodes_[j]->getPosition());
                if (dist < min_distance) {
                    min_distance = dist;
                    nearest_index = j;
                }
            }
        }
        
        sorted_nodes.push_back(farm_nodes_[nearest_index]);
        visited[nearest_index] = true;
        current_pos = farm_nodes_[nearest_index]->getPosition();
    }
    
    for (const auto& node : sorted_nodes) {
        route.push_back(node->getPosition());
    }
    
    return route;
}

bool FarmManager::isInventoryFull() const {
    return inventory_->isFull();
}

void FarmManager::randomDelay(int min_ms, int max_ms) {
    utils::RandomDelay delay;
    delay.delay(min_ms, max_ms);
}

void FarmManager::setState(FarmState new_state) {
    if (current_state_ != new_state) {
        current_state_ = new_state;
        utils::Logger::getInstance().debug("Estado cambiado a: " + 
            std::to_string(static_cast<int>(new_state)));
    }
}

} // namespace farming

