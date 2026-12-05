CC=gcc
CFLAGS=-g -O0 -fno-stack-protector -fno-omit-frame-pointer

ifeq ($(OS),Windows_NT)
SERVER=bin/server.exe
ATTACK=bin/timing_attack.exe
SERVER_LIBS=-lws2_32
RUN_SERVER=./bin/server.exe
else
SERVER=bin/server
ATTACK=bin/timing_attack
SERVER_LIBS=-pthread
RUN_SERVER=./bin/server
endif

.PHONY: all clean run-http

all: $(SERVER) $(ATTACK)

$(SERVER): src/server.c
	mkdir -p bin
	$(CC) $(CFLAGS) src/server.c -o $(SERVER) $(SERVER_LIBS)

$(ATTACK): src/timing_attack.c
	mkdir -p bin
	$(CC) $(CFLAGS) src/timing_attack.c -o $(ATTACK)

run-http: $(SERVER)
	$(RUN_SERVER) http 8080

clean:
	rm -rf $(SERVER) $(ATTACK)
