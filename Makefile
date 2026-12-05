CC=gcc
CFLAGS=-g -O0 -fno-stack-protector -fno-omit-frame-pointer

ifeq ($(OS),Windows_NT)
SERVER_LIBS=-lws2_32
else
SERVER_LIBS=-pthread
endif

.PHONY: all clean run-http

all: bin/server bin/timing_attack

bin/server: src/server.c
	mkdir -p bin
	$(CC) $(CFLAGS) src/server.c -o bin/server $(SERVER_LIBS)

bin/timing_attack: src/timing_attack.c
	mkdir -p bin
	$(CC) $(CFLAGS) src/timing_attack.c -o bin/timing_attack

run-http: bin/server
	./bin/server http 8080

clean:
	rm -rf bin/server bin/timing_attack
