INCLUDE_FILES = world.h

CFLAGS = -g -O0 -Wall

all: dom_make dom_server

dom_make: makeworld.o world.o
	$(CC) $(CFLAGS) $^ -lm -o $@

dom_server: server.o world.o
	$(CC) $(CFLAGS) $^ -lm -o $@

makeworld.o: $(INCLUDE_FILES)
server.o: $(INCLUDE_FILES)
world.o: $(INCLUDE_FILES)
