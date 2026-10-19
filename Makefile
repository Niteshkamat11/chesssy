CC = gcc
RAYLIB = $(HOME)/raylib/src

CFLAGS = -Wall -Wextra -I$(RAYLIB)
LDLIBS = $(RAYLIB)/libraylib.a \
         $(shell pkg-config --libs wayland-client wayland-cursor wayland-egl xkbcommon) \
         -lGL -lm -lpthread -ldl -lrt

chess: chess.c
	$(CC) $(CFLAGS) chess.c $(LDLIBS) -o chess

clean:
	rm -f chess
