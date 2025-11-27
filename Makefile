# VARIATION - MAKEFILE #
#   MADE BY @hanilr    #

CC = gcc
source = vn.c
out = vn

ui = src/ui.c
lib = $(ui)

.PHONY: run clean

run: $(source)
	$(CC) $(source) $(lib) -o $(out)
	./$(out)

clean: $(out)
	rm $(out)