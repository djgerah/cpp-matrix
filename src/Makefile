CPP := g++
CXXFLAGS := -Wall -Werror -Wextra -std=c++20
LDFLAGS := -lgtest -lpthread
GCOV_FLAGS := -fprofile-arcs -ftest-coverage

FILES := *.cpp
OBJECTS := $(FILES:.cpp=.o)
TEST_DIR := tests
TEST_FILES := $(TEST_DIR)/*.cpp

.PHONY: all cpp_matrix.a test valgrind sanitize cppcheck gcov_report clean clang

all: cpp_matrix.a

cpp_matrix.a: 
	$(CPP) $(CXXFLAGS) -c $(FILES)
	ar rcs cpp_matrix.a $(OBJECTS)
	rm -f $(OBJECTS)

test: clean cpp_matrix.a
	$(CPP) $(CXXFLAGS) $(TEST_FILES) $(FILES) $(LDFLAGS) -o $(TEST_DIR)/tests
	./$(TEST_DIR)/tests

valgrind:
	valgrind --tool=memcheck --leak-check=full --show-leak-kinds=all --log-file="memleaks.log" ./$(TEST_DIR)/tests

sanitize:
	$(CPP) $(CXXFLAGS) -fsanitize=address -g $(TEST_FILES) $(FILES) $(LDFLAGS) -o sanitized
	./sanitized

gcov_report: clean test
	mkdir -p report
	$(CPP) $(CXXFLAGS) $(GCOV_FLAGS) $(TEST_FILES) $(FILES) $(LDFLAGS) -o report/test_coverage
	./report/test_coverage
	gcovr -r . --html-details -o ./report/gcov_report.html -f cpp_matrix.cpp
	open ./report/gcov_report.html

clean:
	rm -rf *.o *.a sanitized report $(TEST_DIR)/tests memleaks.log

clang:
	clang-format -style=Google -i *.h *.cpp $(TEST_DIR)/*.cpp