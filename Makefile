# Makefile para mishell

CC = cc
CFLAGS = -Wall -g
SRC_DIR = src
TARGET = mishell

# Archivos fuente
SOURCES = $(SRC_DIR)/shell.c
HEADERS = $(SRC_DIR)/headers.h $(SRC_DIR)/fshell.h

# Compilación
$(TARGET): $(SOURCES) $(HEADERS)
	$(CC) $(CFLAGS) -o $(TARGET) $(SOURCES)

# Limpiar archivos compilados
clean:
	rm -f $(TARGET)

# Ejecutar el shell
run: $(TARGET)
	./$(TARGET)

.PHONY: clean run