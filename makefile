CC =g++
CFLAGS = -Wall
OBJECTS = lab10.o

all: lab10

lab10: lab10.cpp
	$(CC) $(CFLAGS) lab10.cpp -o lab10

clean:
	rm -f lab10
