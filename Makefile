CC = gcc
CFLAGS = -Wall -Wextra 

TARGET = prodcons

SRC = main.c buff.c

all: $(TARGET)

$(TARGET): $(SRC)
	$(CC) $(CFLAGS) $(SRC) -o $(TARGET)

clean:
	rm -f $(TARGET)

run: $(TARGET)
	./$(TARGET) 5 4