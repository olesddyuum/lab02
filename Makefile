CC = gcc
CXX = g++
CFLAGS = -Wall -Wextra -Wpedantic -std=c11 -O2
CXXFLAGS = -Wall -Wextra -std=c++17 -O2

TARGET = vpd_lab2.exe
OBJS = main.o device.o timer.o
EXTRAS = types.exe arrays_exp.exe io_ops_reg.exe preproc_std.exe foreach.exe

.PHONY: all clean run

all: $(TARGET) $(EXTRAS)

$(TARGET): $(OBJS)
	$(CC) $^ -o $@

%.o: %.c
	$(CC) $(CFLAGS) -c $< -o $@

types.exe: types.c
	$(CC) $(CFLAGS) $< -o $@

arrays_exp.exe: arrays_exp.c
	$(CC) $(CFLAGS) $< -o $@

io_ops_reg.exe: io_ops_reg.c
	$(CC) -Wall -Wextra -std=c11 $< -o $@

preproc_std.exe: preproc_std.c
	$(CC) $(CFLAGS) -DDEBUG $< -o $@

foreach.exe: foreach.cpp
	$(CXX) $(CXXFLAGS) $< -o $@

run: $(TARGET)
	./$(TARGET)

clean:
	-del /Q *.o *.i *.s *.exe 2>nul
