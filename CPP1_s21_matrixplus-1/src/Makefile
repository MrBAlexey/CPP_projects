PROJECT=s21_matrix_oop
TARGET=$(PROJECT).a

CC = clang++
FLAGS = -std=c++17 -Wall -Wextra -Werror

OBJDIR = obj/

SOURCES = $(wildcard functions/*.cpp functions/lin_al/*.cpp functions/operations/*.cpp)
OBJECTS = $(patsubst %.cpp, $(OBJDIR)%.o, $(SOURCES))
TEST = s21_test

DATE = $(shell date -R)
P = -pedantic
DB = -g -O0

REMOVE := o a out gcno gcda gcov info html css *.o *.a *.gcno *.gcda *.gcov *.info a.out *.dSYM .clang-format */.clang-format */*/.clang-format *.html *.out $(TEST) $(OBJDIR)


OS := $(shell uname)
UBUNTU := $(shell hostnamectl | grep -o 'Ubuntu')
MAC_X86 := $(shell uname -a | grep -o _X86_64)
MAC_M1 := $(shell uname -a | grep -o _ARM64)

# GTEST_INCLUDE = $(shell brew --prefix googletest)/include
# GTEST_LIB = $(shell brew --prefix googletest)/lib
# GTEST_FLAGS = -DGTEST_HAS_PTHREAD=1 -I$(GTEST_INCLUDE) -L$(GTEST_LIB) -lgtest

ifeq ($(OS), Linux) 
	TEST_LIBS = -lpthread -lm -lgtest
	OPEN = xdg-open
else ifeq ($(UBUNTU), Ubuntu)
	TEST_LIBS = -lpthread -lm -lgtest
	OPEN = open
endif

ifeq ($(MAC_M1), _ARM64)
	TEST_LIBS := $(shell pkg-config --libs --cflags gtest) -lm
	OPEN = open
endif

ifeq ($(MAC_X86), _X86_64)
	TEST_LIBS = $(shell pkg-config --libs --cflags gtest) -lm -lpthread
	OPEN = open
endif

all: clean $(TARGET)

build: all

repo:
	mkdir -p $(OBJDIR)functions/lin_al $(OBJDIR)functions/operations

$(OBJDIR)%.o: %.cpp | repo
	$(CC) $(FLAGS) -c $< -o $@

$(TARGET): repo $(OBJECTS)
	ar rcs $(TARGET) $(OBJDIR)functions/*.o $(OBJDIR)functions/lin_al/*.o $(OBJDIR)functions/operations/*.o
	ranlib $(TARGET)

test: reset $(TARGET)
#	mkdir -p logs
	$(CC) $(FLAGS) tests/*.cpp $(OBJECTS) $(TEST_LIBS) -o $(TEST)
	./$(TEST)

brew:
	curl -fsSL https://rawgit.com/kube/42homebrew/master/install.sh | zsh
	reset
	brew install lcov
	brew install gtest
	sleep 1
	reset

# gcov_flag:
# 	$(eval FLAGS += -fprofile-arcs -ftest-coverage --coverage)

# gcov_report: clean gcov_flag test
# 	mkdir -p report
# 	lcov --capture --directory . --output-file coverage.info
# 	genhtml coverage.info --output-directory report
# 	rm -rf *.gcno *.gcda *.gcov *.info $(OBJDIR)functions/*.gcno
# 	xdg-open report/functions/index.html

# gcov_report_true: clean gcov_flag test
# 	mkdir -p report
# 	gcovr -r . --html --html-details -o report.html
# 	rm -rf *.gcno *.gcda *.gcov *.info $(OBJDIR)functions/*.gcno
# 	$(OPEN) report.html

# gcov_report_true: clean s21_matrix_oop.a
# 	$(CC) $(FLAGS) $(GTEST_FLAGS) --coverage functions/*.cpp functions/lin_al/*.cpp functions/operations/*.cpp tests/*.cpp s21_matrix_oop.a $(TEST_LIBS) -o report.out
# 	./report.out
# 	gcovr -r . --html-details -o report.html --exclude tests/*.cpp
# 	$(OPEN) report.html

fix:
	cp ../materials/linters/.clang-format ../src/.clang-format
	cp ../materials/linters/.clang-format ../src/functions/.clang-format
	cp ../materials/linters/.clang-format ../src/functions/lin_al/.clang-format
	cp ../materials/linters/.clang-format ../src/functions/operations/.clang-format
	cp ../materials/linters/.clang-format ../src/tests/.clang-format
	
	clang-format -n *.h functions/*.cpp functions/lin_al/*.cpp functions/operations/*.cpp tests/*.cpp tests/*.cpp
	clang-format -i *.h functions/*.cpp functions/lin_al/*.cpp functions/operations/*.cpp tests/*.cpp tests/*.cpp
	sleep 1
	reset
	clang-format -n functions/*.cpp functions/lin_al/*.cpp functions/operations/*.cpp tests/*.cpp

add_db_flag:
	$(eval FLAGS += $(DB))
mem: clean add_db_flag test
ifeq ($(OS),Linux)
# --trace-children (yes или no, по умолчанию no) разрешает 	трассировку процессов,
# 		запущенных анализируемой программой с помощью системного вызова exec.
# --track-fds (yes или no, по умолчанию no) заставляет valgrind выдать список открытых дескрипторов файлов при окончании работы.
# --leak-check включает (значение yes, summary или full) или отключает (значение no) функцию обнаружения утечек памяти. 
# 		Стоит отметить, что при использовании значения summary, memcheck выдает лишь краткую информацию об утечках памяти, 
# 		тогда как при других значениях, кроме сводной информации, будет выдаваться еще и информация о месте, 
#		в котором происходит эта утечка памяти.	

# Still reachable обычно означает, что valgrind нашел указатель на начало не освобожденного блока памяти, 
#	что во многих случаях связано с выделением глобальных переменных и т.п. вещей. 
#	Обычно эта информация показывается только при указании опции --show-reachable со значением yes.

	valgrind -s --trace-children=yes --track-fds=yes --track-origins=yes --leak-check=full --show-leak-kinds=all --show-reachable=yes ./$(TEST)
else
	leaks --atExit -- ./$(TEST)
endif

cpp: reset
	cppcheck --enable=all --suppress=missingIncludeSystem --language=c++ ./*.cpp *.h ./tests/*.cpp ./functions/*/*.cpp 

rebuild: clean build
	
clean:
	rm -rf $(REMOVE) report logs
	reset

reset:
	reset | bash