# Proyecto Educativo - Simulación de Algoritmos

## ⚠️ ADVERTENCIA IMPORTANTE

Este es un **proyecto puramente educativo** que demuestra conceptos de programación y algoritmos. Este código:

- ✅ **NO** interactúa con World of Warcraft ni ningún juego real
- ✅ **NO** manipula memoria de procesos externos
- ✅ **NO** incluye técnicas de evasión o hacking
- ✅ Es una **simulación educativa** de conceptos algorítmicos

## 📚 Conceptos Educativos Demostrados

Este proyecto implementa y demuestra los siguientes conceptos de programación:

### 1. Algoritmo A* (Pathfinding)
- Implementación completa del algoritmo A* para búsqueda de caminos
- Uso de heurísticas para optimización
- Estructuras de datos eficientes (priority queue, hash maps)

### 2. Gestión de Inventario
- Sistema de slots y stacks
- Operaciones CRUD sobre items
- Cálculo de valores y capacidades

### 3. Simulación de Comportamiento
- Máquinas de estado finitas
- Delays aleatorios para comportamiento natural
- Gestión de ciclos y rutas

### 4. Arquitectura de Software
- Separación de responsabilidades
- Uso de namespaces
- Gestión de memoria con smart pointers
- Sistema de logging

## 🏗️ Estructura del Proyecto

```
wowfarm/
├── CMakeLists.txt          # Configuración de CMake
├── include/                # Headers
│   ├── pathfinding/
│   │   ├── node.h
│   │   └── astar.h
│   ├── farming/
│   │   └── farm_manager.h
│   ├── inventory/
│   │   └── inventory_manager.h
│   └── utils/
│       ├── logger.h
│       └── random_delay.h
├── src/                    # Implementaciones
│   ├── pathfinding/
│   │   ├── node.cpp
│   │   └── astar.cpp
│   ├── farming/
│   │   └── farm_manager.cpp
│   ├── inventory/
│   │   └── inventory_manager.cpp
│   ├── utils/
│   │   ├── logger.cpp
│   │   └── random_delay.cpp
│   └── main.cpp
└── README.md
```

## 🔨 Compilación

### Requisitos
- CMake 3.15 o superior
- Compilador C++17 (GCC, Clang, o MSVC)

### Pasos de compilación

```bash
# Crear directorio de build
mkdir build
cd build

# Configurar con CMake
cmake ..

# Compilar
cmake --build .

# Ejecutar
./WoWFarmEducational  # Linux/Mac
# o
WoWFarmEducational.exe  # Windows
```

## 📖 Uso

El programa ejecuta tres demostraciones:

1. **Pathfinding A***: Encuentra el camino óptimo entre nodos
2. **Gestión de Inventario**: Demuestra operaciones de inventario
3. **Sistema de Granja**: Simula un ciclo de recolección

## 🧪 Conceptos de Programación Aprendidos

### Algoritmos
- **A***: Algoritmo de búsqueda de caminos con heurística
- **Greedy**: Algoritmo simple para optimización de rutas
- **Random Delays**: Simulación de comportamiento humano

### Estructuras de Datos
- Priority Queues
- Hash Maps/Unordered Maps
- Vectors y Lists
- Smart Pointers (shared_ptr)

### Patrones de Diseño
- Singleton (Logger)
- State Machine (FarmManager)
- Manager Pattern (InventoryManager)

## 📝 Notas Educativas

### ¿Por qué A*?
El algoritmo A* es fundamental en:
- Videojuegos (NPCs, pathfinding)
- Robótica (navegación)
- Sistemas de navegación GPS
- IA y búsqueda de soluciones

### ¿Por qué Simulación?
Las simulaciones permiten:
- Probar algoritmos sin riesgo
- Entender comportamiento de sistemas
- Optimizar antes de implementación real
- Aprender sin consecuencias

## ⚖️ Consideraciones Éticas

Este proyecto es educativo. En el mundo real:

- ❌ **NO** uses bots en juegos online (viola Términos de Servicio)
- ❌ **NO** manipules memoria de procesos sin autorización
- ❌ **NO** crees software para evadir sistemas de seguridad
- ✅ **SÍ** aprende algoritmos y conceptos de programación
- ✅ **SÍ** usa estos conocimientos en proyectos legítimos

## 📚 Recursos de Aprendizaje

- [Algoritmo A* - Wikipedia](https://es.wikipedia.org/wiki/Algoritmo_A*)
- [Pathfinding en Videojuegos](https://www.redblobgames.com/pathfinding/a-star/introduction.html)
- [C++ Moderno (C++17)](https://en.cppreference.com/w/cpp/17)

## 🤝 Contribuciones

Este es un proyecto educativo. Siéntete libre de:
- Mejorar los algoritmos
- Añadir más ejemplos
- Documentar mejor el código
- Crear tests unitarios

## 📄 Licencia

Este proyecto es de código abierto para fines educativos.

---

**Recuerda**: Este código es para aprender, no para usar en juegos reales. Respeta los Términos de Servicio de los juegos y las leyes de tu país.

