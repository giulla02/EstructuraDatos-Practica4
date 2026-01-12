# Compilador y opciones
CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

# Carpetas
SRC_DIR   = src
OBJ_DIR   = build
BIN       = $(OBJ_DIR)/main

# Ficheros
SOURCES = $(SRC_DIR)/main.cpp \
          $(SRC_DIR)/evento.cpp \
          $(SRC_DIR)/arbol_eventos.cpp

OBJECTS = $(SOURCES:$(SRC_DIR)/%.cpp=$(OBJ_DIR)/%.o)

# Regla principal
all: $(BIN)

# Crear carpeta build si no existe
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Compilación de objetos
$(OBJ_DIR)/%.o: $(SRC_DIR)/%.cpp | $(OBJ_DIR)
	$(CXX) $(CXXFLAGS) -c $< -o $@

# Enlazado
$(BIN): $(OBJECTS)
	$(CXX) $(CXXFLAGS) $^ -o $@

# Limpieza
clean:
	rm -rf $(OBJ_DIR)/*.o $(BIN)
	rm -rf doc/output

# Documentación
doc:
	doxygen doc/Doxyfile

.PHONY: all clean doc