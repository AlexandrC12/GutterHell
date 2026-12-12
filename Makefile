CC ?= cc
CFLAGS ?= -O2 -march=native -ffast-math -Wall -Wno-unused-function -Wno-misleading-indentation
gutterhell: src/*.c src/*.h
	$(CC) $(CFLAGS) -D_GNU_SOURCE -o $@ src/main.c -lX11 -lm -lpthread -ldl
WINCC ?= i686-w64-mingw32-gcc
win: GutterHell.exe
GutterHell.exe: src/*.c src/*.h
	$(WINCC) -O2 -ffast-math -Wall -Wno-unused-function -Wno-misleading-indentation -o $@ src/main_win.c -mwindows -static -static-libgcc -lgdi32 -lwinmm -lm
run: gutterhell
	./gutterhell
clean:
	rm -f gutterhell GutterHell.exe
.PHONY: run clean win
