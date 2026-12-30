C_COMPILER       = gcc
C_OPTIONS        = -Wall -pedantic -g
C_LINK_OPTIONS   = -lm 
COV_OPTIONS      = --coverage
CUNIT_LINK       = -lcunit
VALGRIND_OPTIONS = --leak-check=full --error-exitcode=1 --show-leak-kinds=all
VALGRIND_QUIET   = --quie
MODULES          = `sdl2-config --cflags --libs`

# add header files here
HDRS := nibbles.h nibbles_logic.h

# add source files here
SRCS := nibbles.c nibbles_logic.c

# generate names of object files
OBJS := $(SRCS:.c=.o)

# name of executable
EXEC := run_nibbles

# default recipe
all: run_nibbles

# recipe for building object files
#$(OBJS): $(@:.o=.c) $(HDRS) Makefile
#    $(C_COMPILER) -o $@ $(@:.o=.c) -c $(C_OPTIONS)

run_nibbles: $(OBJS) main.o $(HDRS) Makefile
	$(C_COMPILER) $(C_OPTIONS) -o $@ $(OBJS) main.o $(MODULES)

test_nibbles: test_unit_nibbles.o test_unit_nibbles.c $(HDRS)
	$(C_COMPILER) $(C_OPTIONS) test_unit_nibbles.c $(SRCS) -o $@ $(MODULES) $(CUNIT_LINK)

test: test_nibbles
	./test_nibbles

cov_backend: # enter files and .h files
	$(C_COMPILER) $(C_OPTIONS) $(COV_OPTIONS) $< $(word 2, $^) $(word 3, $^) $(word 4, $^) $(word 5, $^) $(word 6, $^) $(word 7, $^) -o $@ -lm

run_coverage: cov_backend
	./cov_backend --mode=silent

coverage:
	make run_coverage
	lcov --rc lcov_branch_coverage=1 --capture --directory . --output-file coverage_backend.info 
	lcov --rc lcov_branch_coverage=1 --add-tracefile coverage_backend.info -o coverage.info
	genhtml coverage.info --rc lcov_branch_coverage=1 --output-directory out_cov
	@echo "#####################################################"
	@echo "# Test coverage available at: '/out_cov/index.html' #"
	@echo "#####################################################"
	rm -f *.gcno *.gcda

memcheck: 

# recipe to clean the workspace
clean:
	clear
	rm -f $(EXEC) test_nibbles test_unit_nibbles.o $(OBJS) main.o

.PHONY: all clean