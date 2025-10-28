# ----------------------------------------------------
# Makefile for Task 2B - Astroworld
# Roll Number: 106124038
# ----------------------------------------------------

CC = gcc
CFLAGS = -Wall -Wextra

# Executable targets
all: subtask1 subtask2

subtask1: subtask1.c
	$(CC) $(CFLAGS) subtask1.c -o subtask1.exe

subtask2: subtask2.c
	$(CC) $(CFLAGS) subtask2.c -o subtask2.exe

# Clean up build files
clean:
	del *.exe

.PHONY: all clean
