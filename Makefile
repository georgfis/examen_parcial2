# Makefile para Motor-Cargo Simulation

CXX = g++
CXXFLAGS = -std=c++11 -Wall -Wextra -O2 -Iinclude
LDFLAGS = -lm

# Directorios
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj
BIN_DIR = bin
RES_DIR = results

# Archivos fuente
SOURCES = $(wildcard $(SRC_DIR)/*.cpp)
OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Ejecutable
TARGET = $(BIN_DIR)/motor_cargo

# Regla principal
all: directories $(TARGET)

# Crear directorios necesarios
directories:
	@mkdir -p $(OBJ_DIR) $(BIN_DIR) $(RES_DIR)

# Compilar ejecutable
$(TARGET): $(OBJECTS)
	$(CXX) $(OBJECTS) -o $@ $(LDFLAGS)
	@echo "Compilación exitosa: $(TARGET)"

# Compilar archivos objeto
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Ejecutar simulación
run: all
	@echo "Ejecutando simulación..."
	./$(TARGET)

# Limpiar archivos generados
clean:
	rm -rf $(OBJ_DIR) $(BIN_DIR)
	@echo "Archivos de compilación eliminados"

# Limpiar resultados también
cleanall: clean
	rm -rf $(RES_DIR)/*.dat $(RES_DIR)/*.png
	@echo "Resultados eliminados"

# Generar documentación con Doxygen
docs:
	doxygen Doxyfile

# Ayuda
help:
	@echo "Comandos disponibles:"
	@echo "  make          - Compila el proyecto"
	@echo "  make run      - Compila y ejecuta la simulación"
	@echo "  make clean    - Elimina archivos de compilación"
	@echo "  make cleanall - Elimina compilación y resultados"
	@echo "  make docs     - Genera documentación con Doxygen"

.PHONY: all directories run clean cleanall docs help