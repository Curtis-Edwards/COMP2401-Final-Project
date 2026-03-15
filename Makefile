
CC = gcc
CFLAGS = -Wall -g

TARGET = final_project

SRCS = main.c helpers.c ghost.c hunters.c

OBJS = main.o helpers.o ghost.o hunters.o

all: $(TARGET)

$(TARGET): $(OBJS)
	$(CC) $(CFLAGS) -o $(TARGET) $(OBJS)


main.o: main.c defs.h helpers.h ghost.h hunters.h
	$(CC) $(CFLAGS) -c main.c -o main.o

helpers.o: helpers.c defs.h helpers.h
	$(CC) $(CFLAGS) -c helpers.c -o helpers.o

ghost.o: ghost.c defs.h helpers.h ghost.h
	$(CC) $(CFLAGS) -c ghost.c -o ghost.o

hunters.o: hunters.c defs.h helpers.h hunters.h
	$(CC) $(CFLAGS) -c hunters.c -o hunters.o

clean:
	rm -f $(OBJS) $(TARGET)