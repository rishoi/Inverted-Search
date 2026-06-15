# Generate object files from all .c files
OBJ = $(patsubst %.c, %.o, $(wildcard *.c))


# Target to create executable file
output : $(OBJ)

	# Link all object files to create executable
	gcc -o $@ $^


# Rule to generate .o file from .c file
%.o : %.c

	# Compile source file into object file
	gcc -c $<


# Remove generated files
clean:

	# Delete all object files and executable
	rm *.o output