CC = gcc
CFLAGS = -Wall -Wextra -Iinclude
SRC = src/main.c src/users.c src/security.c src/catalogo.c src/prestamos.c src/reportes.c src/archivos.c src/interfaz.c
TARGET = biblioteca

.PHONY: all run clean

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) -o $(TARGET) $(SRC)

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(TARGET) $(TARGET).exe