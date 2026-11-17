CC = gcc
RAYLIB = $(HOME)/raylib/src

CFLAGS = -Wall -Wextra -I$(RAYLIB)
LDLIBS = $(RAYLIB)/libraylib.a \
         $(shell pkg-config --libs wayland-client wayland-cursor wayland-egl xkbcommon) \
         -lGL -lm -lpthread -ldl -lrt

chess: chess.c board.c Makefile
	$(CC) $(CFLAGS) -O2 board.c board_state.c input.c chess.c sound.c timer.c theme.c pieces.c movement.c $(LDLIBS) -o chess

clean:
	rm -f chess
