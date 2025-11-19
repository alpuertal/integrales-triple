# Makefile para el proyecto de Calculo de Masa y Centro de Masa
# Universidad Nacional de Colombia - Calculo Vectorial

# Compilador y flags
CC = gcc
CFLAGS = -Wall -Wextra -pedantic -std=c99 -O2
LDFLAGS = -lm

# Directorios
SRC_DIR = src
INC_DIR = include
OBJ_DIR = obj

# Archivos fuente y objetos
SOURCES = $(SRC_DIR)/main.c $(SRC_DIR)/integracion.c $(SRC_DIR)/densidades.c
OBJECTS = $(OBJ_DIR)/main.o $(OBJ_DIR)/integracion.o $(OBJ_DIR)/densidades.o

# Nombre del ejecutable
TARGET = centro_masa

# Regla principal
all: $(OBJ_DIR) $(TARGET)

# Crear directorio de objetos
$(OBJ_DIR):
	mkdir -p $(OBJ_DIR)

# Enlazar el ejecutable
$(TARGET): $(OBJECTS)
	$(CC) $(OBJECTS) -o $(TARGET) $(LDFLAGS)

# Compilar main.c
$(OBJ_DIR)/main.o: $(SRC_DIR)/main.c $(INC_DIR)/densidades.h $(INC_DIR)/integracion.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/main.c -o $(OBJ_DIR)/main.o

# Compilar integracion.c
$(OBJ_DIR)/integracion.o: $(SRC_DIR)/integracion.c $(INC_DIR)/integracion.h $(INC_DIR)/densidades.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/integracion.c -o $(OBJ_DIR)/integracion.o

# Compilar densidades.c
$(OBJ_DIR)/densidades.o: $(SRC_DIR)/densidades.c $(INC_DIR)/densidades.h
	$(CC) $(CFLAGS) -c $(SRC_DIR)/densidades.c -o $(OBJ_DIR)/densidades.o

# Limpiar archivos generados
clean:
	rm -rf $(OBJ_DIR) $(TARGET) resultados.csv

# Limpiar solo objetos
clean-obj:
	rm -rf $(OBJ_DIR)

# Ejecutar el programa
run: $(TARGET)
	./$(TARGET)

# Regla para mostrar ayuda
help:
	@echo "Opciones disponibles:"
	@echo "  make        - Compilar el proyecto"
	@echo "  make clean  - Eliminar archivos generados"
	@echo "  make run    - Compilar y ejecutar"
	@echo "  make help   - Mostrar esta ayuda"

.PHONY: all clean clean-obj run help
