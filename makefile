OBJ := $(patsubst %.c, %.o, $(wildcard *.c))
calc : $(OBJ)
	gcc -o $@ $^
	clean:
	rm *.exe *.calc