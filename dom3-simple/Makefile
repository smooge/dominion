INCLUDE_FILES = world.h

CFLAGS = -g -O0 -Wall

all: dom_make dom_server

dom_make: makeworld.o world.o
	$(CC) $(CFLAGS) $^ -lm -o $@

dom_server: server.o world.o server_commands.o
	$(CC) $(CFLAGS) $^ -lm -o $@

#%.o : %.c $(INCLUDE_FILES)
%.o: %.c world.h

makeworld.o: makeworld.c $(INCLUDE_FILES)
server.o: server.c $(INCLUDE_FILES)
server_commands.o: server_commands.c $(INCLUDE_FILES)
world.o: world.c $(INCLUDE_FILES)
