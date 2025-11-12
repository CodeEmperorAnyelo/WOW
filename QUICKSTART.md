# Guía Rápida - Proyecto Educativo

## 🚀 Inicio Rápido

### Windows

1. **Compilar el proyecto:**
   ```batch
   build.bat
   ```

2. **Ejecutar el programa:**
   ```batch
   run.bat
   ```
   
   O manualmente:
   ```batch
   cd build
   WoWFarmEducational.exe
   ```

### Linux/Mac

1. **Compilar:**
   ```bash
   mkdir build && cd build
   cmake ..
   make
   ```

2. **Ejecutar:**
   ```bash
   ./WoWFarmEducational
   ```

## 📋 Requisitos

- **CMake 3.15+**
- **Compilador C++17:**
  - Windows: MinGW-w64 o Visual Studio 2019+
  - Linux: GCC 7+ o Clang 5+
  - Mac: Xcode Command Line Tools

## 🧪 Verificar Instalación

```bash
# Verificar CMake
cmake --version

# Verificar compilador C++
g++ --version  # Linux/Mac
gcc --version  # MinGW
cl            # Visual Studio
```

## 📊 Salida Esperada

El programa ejecutará tres demostraciones:

1. **Pathfinding A***: Muestra el camino encontrado entre nodos
2. **Gestión de Inventario**: Demuestra operaciones de inventario
3. **Sistema de Granja**: Simula un ciclo de recolección

También se generará un archivo de log: `educational_simulation.log`

## 🔧 Solución de Problemas

### Error: CMake no encontrado
- Instala CMake desde: https://cmake.org/download/
- Añade CMake al PATH del sistema

### Error: Compilador no encontrado
- **Windows**: Instala MinGW-w64 o Visual Studio Build Tools
- **Linux**: `sudo apt-get install build-essential` (Ubuntu/Debian)
- **Mac**: `xcode-select --install`

### Error de compilación
- Verifica que tienes C++17 habilitado
- Asegúrate de que todos los archivos están en su lugar
- Revisa los mensajes de error de CMake

## 📚 Próximos Pasos

1. Lee el `README.md` para entender los conceptos
2. Explora el código en `src/` y `include/`
3. Modifica los ejemplos para experimentar
4. Añade tus propias funcionalidades

## ⚠️ Recordatorio

Este es un proyecto **puramente educativo**. No interactúa con juegos reales.

