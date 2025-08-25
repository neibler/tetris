CC = gcc
CFLAGS = -Wall -Wextra -g
LDFLAGS = -lncurses
TARGET = tetris
OBJS = tetris.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS) $(LDFLAGS)

tetris.o: tetris.c tetris.h
	$(CC) $(CFLAGS) -c tetris.c

run: $(TARGET)
	./$(TARGET)

clean:
	rm -f $(OBJS) $(TARGET)