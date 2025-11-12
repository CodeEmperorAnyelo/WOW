#include <iostream>
#include <memory>
#include <vector>
#include "pathfinding/node.h"
#include "pathfinding/astar.h"
#include "farming/farm_manager.h"
#include "inventory/inventory_manager.h"
#include "utils/logger.h"

// PROYECTO EDUCATIVO - SIMULACIÓN
// Este código es puramente educativo y demuestra conceptos de:
// - Algoritmos de pathfinding (A*)
// - Gestión de inventario
// - Simulación de comportamiento
// NO está diseñado para interactuar con World of Warcraft real

void demonstratePathfinding() {
    std::cout << "\n=== Demostración de Pathfinding A* ===" << std::endl;
    
    // Crear nodos de ejemplo
    std::vector<std::shared_ptr<pathfinding::Node>> nodes;
    
    // Crear una cuadrícula simple de nodos
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            pathfinding::Point pos(i * 10.0f, 0.0f, j * 10.0f);
            auto node = std::make_shared<pathfinding::Node>(pos, i * 5 + j);
            nodes.push_back(node);
        }
    }
    
    // Conectar nodos vecinos
    for (int i = 0; i < 5; ++i) {
        for (int j = 0; j < 5; ++j) {
            int idx = i * 5 + j;
            if (i > 0) nodes[idx]->addNeighbor(nodes[(i-1)*5 + j]);
            if (i < 4) nodes[idx]->addNeighbor(nodes[(i+1)*5 + j]);
            if (j > 0) nodes[idx]->addNeighbor(nodes[i*5 + (j-1)]);
            if (j < 4) nodes[idx]->addNeighbor(nodes[i*5 + (j+1)]);
        }
    }
    
    // Encontrar camino usando A*
    pathfinding::AStar astar;
    auto path = astar.findPath(nodes[0], nodes[24]);
    
    std::cout << "Camino encontrado desde nodo 0 hasta nodo 24:" << std::endl;
    std::cout << "Número de pasos: " << path.size() << std::endl;
}

void demonstrateInventory() {
    std::cout << "\n=== Demostración de Gestión de Inventario ===" << std::endl;
    
    inventory::InventoryManager inventory(20);
    
    // Añadir algunos items
    inventory.addItem(inventory::Item("Ore", 5, 10, 20));
    inventory.addItem(inventory::Item("Herb", 3, 15, 20));
    inventory.addItem(inventory::Item("Gem", 1, 100, 10));
    
    std::cout << "Slots usados: " << inventory.getUsedSlots() << "/20" << std::endl;
    std::cout << "Valor total: " << inventory.getTotalValue() << std::endl;
    std::cout << "Cantidad de Ore: " << inventory.getItemQuantity("Ore") << std::endl;
}

void demonstrateFarming() {
    std::cout << "\n=== Demostración de Sistema de Granja ===" << std::endl;
    
    farming::FarmManager farm_manager;
    
    // Crear nodos de granja
    std::vector<std::shared_ptr<pathfinding::Node>> farm_nodes;
    for (int i = 0; i < 5; ++i) {
        pathfinding::Point pos(i * 50.0f, 0.0f, 0.0f);
        auto node = std::make_shared<pathfinding::Node>(pos, i);
        farm_nodes.push_back(node);
    }
    
    farm_manager.initializeFarmRoutes(farm_nodes);
    
    std::cout << "Ejecutando ciclo de granja simulado..." << std::endl;
    farm_manager.executeFarmCycle();
    
    std::cout << "Estado final: " << static_cast<int>(farm_manager.getState()) << std::endl;
}

int main() {
    std::cout << "========================================" << std::endl;
    std::cout << "  PROYECTO EDUCATIVO - SIMULACIÓN" << std::endl;
    std::cout << "  Algoritmos y Conceptos de Programación" << std::endl;
    std::cout << "========================================" << std::endl;
    std::cout << "\nNOTA: Este es un proyecto educativo que demuestra" << std::endl;
    std::cout << "conceptos de programación. NO interactúa con juegos reales." << std::endl;
    
    // Configurar logger
    utils::Logger::getInstance().setLogFile("educational_simulation.log");
    utils::Logger::getInstance().info("Iniciando simulación educativa");
    
    try {
        demonstratePathfinding();
        demonstrateInventory();
        demonstrateFarming();
        
        std::cout << "\n=== Simulación completada ===" << std::endl;
        utils::Logger::getInstance().info("Simulación completada exitosamente");
        
    } catch (const std::exception& e) {
        std::cerr << "Error: " << e.what() << std::endl;
        utils::Logger::getInstance().error("Error en simulación: " + std::string(e.what()));
        return 1;
    }
    
    return 0;
}

