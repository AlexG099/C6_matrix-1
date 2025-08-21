CC = gcc
FLAGS = -Wall -Werror -Wextra -std=c11

GCOV_FLAGS=-fprofile-arcs -ftest-coverage

MATRIX = $(wildcard s21_*.c)
OBJECTS = $(patsubst %.c, $(OBJDIR)%.o, $(MATRIX))

OBJ = obj

TEST = $(wildcard tests/*.c)
LIBA = s21_matrix.a

ifeq ($(shell uname -s), Linux) 
	LINK_FLAGS += $(shell pkg-config --libs --cflags check)
endif

ifeq ($(shell uname -s), Darwin)
	LINK_FLAGS += $(shell pkg-config --libs --cflags check) -lm
endif

all: clean $(LIBA)

build: all

repo:
	mkdir -p $(OBJ)

$(OBJDIR)%.o: %.c
	$(CC) $(FLAGS) -c $< -o obj/$@

s21_matrix.a: repo $(OBJECTS)
	ar rcs $(LIBA) $(OBJ)/s21_*.o
	ranlib $(LIBA)

test: s21_matrix.a
	$(CC) $(FLAGS) $(TEST) -o test $(LIBA) ${LINK_FLAGS} 
	./test

gcov_flag:
	$(eval FLAGS += -fprofile-arcs -ftest-coverage --coverage)

gcov_report: clean gcov_flag test
	mkdir -p report
	lcov --capture --directory . --output-file coverage.info
	genhtml coverage.info --output-directory report
	rm -rf *.gcno *.gcda *.gcov *.info obj/*.gcno obj/*.gcda obj/*.gcov obj/*.info
	open report/src/index.html

lcov_report: clean gcov_flag test 
	mkdir -p report
	gcovr -r . --html --html-details  -o ./report/report.html
	rm -rf *.gcno *.gcda *.gcov *.info obj/*.gcno obj/*.gcda obj/*.gcov obj/*.info
	open report/report.html

style:
	cp ../materials/linters/.clang-format ../src/.clang-format
	cp ../materials/linters/.clang-format ../src/tests/.clang-format
	clang-format -n *.h *.c tests/*.c
	clang-format -i *.h *.c tests/*.c
	sleep 1
	clang-format -n *.h *.c tests/*.c

leaks: test
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./test

ifeq ($(UNAME_S), Linux) 
	valgrind --leak-check=full --show-leak-kinds=all --track-origins=yes ./test
endif
ifeq ($(UNAME_S), Darwin) 
	leaks -quiet -atExit -- ./test
endif


clean:
	rm -fr *.a *.out *.gch *.gcno *.gcda test gcov_test ./report logs/*.log .clang-format */.clang-format ./obj

.PHONY: s21_matrix.a #Marks the s21_matrix.a target as a phony target, which means that it's not a real file, but a command to be executed