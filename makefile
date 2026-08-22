OBJ := $(patsubst %.c,%.o,$(filter-out input_file.c,$(wildcard *.c)))

source2html.out: $(OBJ)
	gcc -o $@ $^

clean:
	rm *.o source2html.out