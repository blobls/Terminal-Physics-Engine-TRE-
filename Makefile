CC = gcc
WIN_CC = x86_64-w64-mingw32-gcc
MAC_CC = clang
CFLAGS = -Wall -I.
LIBS = -lm
SRC = main.c api/physics.c

.PHONY: all linux windows mac clean

linux:
	$(CC) $(CFLAGS) -o builds/engphysb $(SRC) $(LIBS)

windows:
	$(WIN_CC) $(CFLAGS) -o builds/engphysb.exe $(SRC) $(LIBS)

mac:
	$(MAC_CC) $(CFLAGS) -o builds/engphysbm $(SRC) $(LIBS)

clean:
	rm -f game game.exe