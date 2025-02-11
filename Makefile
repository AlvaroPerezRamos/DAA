# Nombre del ejecutable
TARGET = ram_simulator

# Directorios
SRC_DIR = src
INCLUDE_DIR = includes
BUILD_DIR = obj
BIN_DIR = bin

# Compilador y flags
CXX = g++
CXXFLAGS = -Wall -Wextra -std=c++17 -I$(INCLUDE_DIR)

# Obtener archivos fuente y generar nombres de objetos
SOURCES = $(wildcard $(SRC_DIR)/*.cc)
OBJECTS = $(patsubst $(SRC_DIR)/%.cc, $(BUILD_DIR)/%.o, $(SOURCES))

# Regla principal para compilar el ejecutable en 'bin/'
$(BIN_DIR)/$(TARGET): $(OBJECTS)
	@mkdir -p $(BIN_DIR)
	$(CXX) $(CXXFLAGS) $(OBJECTS) -o $(BIN_DIR)/$(TARGET)

# Regla para compilar archivos fuente a objetos
$(BUILD_DIR)/%.o: $(SRC_DIR)/%.cc
	@mkdir -p $(BUILD_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Limpiar archivos compilados
clean:
	rm -rf $(BUILD_DIR) $(BIN_DIR)

# Regla para ejecutar el programa
run: $(BIN_DIR)/$(TARGET)
	./$(BIN_DIR)/$(TARGET)

# Regla por defecto
.PHONY: all clean run
all: $(BIN_DIR)/$(TARGET)
