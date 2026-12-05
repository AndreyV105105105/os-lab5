CC = gcc
CFLAGS = -Wall -Wextra -Wpedantic -O2

ifeq ($(OS),Windows_NT)
    RM = cmd /C del /Q /F
endif

all: impl1.dll impl2.dll linked.exe runtime.exe

impl1.dll: impl1.c contracts.h
	$(CC) $(CFLAGS) -DBUILD_DLL -shared -o $@ $< -lm

impl2.dll: impl2.c contracts.h
	$(CC) $(CFLAGS) -DBUILD_DLL -shared -o $@ $< -lm

libimpl1.dll.a: impl1.def
	dlltool -D impl1.dll -d impl1.def -l $@

linked.exe: linked.c console.o console.h contracts.h libimpl1.dll.a | impl1.dll
	$(CC) $(CFLAGS) -DUSE_IMPORT -o $@ linked.c console.o libimpl1.dll.a

runtime.exe: runtime.c console.o console.h contracts.h
	$(CC) $(CFLAGS) -o $@ runtime.c console.o

console.o: console.c console.h contracts.h
	$(CC) $(CFLAGS) -c -o $@ console.c

clean:
	-$(RM) impl1.dll impl2.dll libimpl1.dll.a linked.exe runtime.exe console.o

.PHONY: all clean
