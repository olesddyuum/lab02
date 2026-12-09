CC = gcc
CFLAGS = -Wall -Wextra

.PHONY: all clean

all: types.exe overflow.exe pointers.exe arrays.exe strings.exe timer_load.exe

types.exe: types.c
	$(CC) $(CFLAGS) types.c -o types.exe

overflow.exe: overflow.c
	$(CC) $(CFLAGS) overflow.c -o overflow.exe

pointers.exe: pointers.c
	$(CC) $(CFLAGS) pointers.c -o pointers.exe

arrays.exe: arrays.c
	$(CC) $(CFLAGS) arrays.c -o arrays.exe

strings.exe: strings.c
	$(CC) $(CFLAGS) strings.c -o strings.exe

timer_load.exe: timer_load.c
	$(CC) $(CFLAGS) timer_load.c -o timer_load.exe

clean:
	-del /Q types.exe overflow.exe pointers.exe arrays.exe strings.exe timer_load.exe 2>nul
