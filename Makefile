CC = gcc

CFLAGS = -Wall -g -Iheaders

SDL_CFLAGS = $(shell pkg-config --cflags sdl3 SDL3-image SDL3-ttf)
SDL_LIBS   = $(shell pkg-config --libs sdl3 SDL3-image SDL3-ttf)

SRC = main.c
OUT = main.exe

all: $(OUT)

$(OUT): $(SRC)
	$(CC) $(CFLAGS) $(SDL_CFLAGS) $(SRC) -o $(OUT) $(SDL_LIBS)

clean:
	del $(OUT)