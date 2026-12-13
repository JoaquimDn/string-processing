CXX      = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -O2

LIB = chars.cpp tokenizer.cpp textio.cpp editing.cpp selection.cpp \
      transform.cpp search.cpp benchmark.cpp individual.cpp

all: strings tests

strings: main.cpp $(LIB) *.h
	$(CXX) $(CXXFLAGS) main.cpp $(LIB) -o $@

tests: tests.cpp $(LIB) *.h
	$(CXX) $(CXXFLAGS) tests.cpp $(LIB) -o $@

clean:
	rm -f strings tests

.PHONY: all clean
