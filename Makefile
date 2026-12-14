CC = gcc
CFLAGS = -Wall -Wextra -std=c11 -g
TARGET = app
OBJS = main.o laptops.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(LDFLAGS) $^ -o $@

main.o: main.c laptops.h
	$(CC) $(CFLAGS) -c $< -o $@

laptops.o: laptops.c laptops.h
	$(CC) $(CFLAGS) -c $< -o $@

clean:
	rm -f $(OBJS) $(TARGET)

run: $(TARGET)
	./$(TARGET)
