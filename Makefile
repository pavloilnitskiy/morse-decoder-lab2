CXX = g++
CXXFLAGS = -std=c++17 -Wall -Wextra -Iinclude

all: morse_prof

morse_prof: src/MorseTree.cpp src/MorseDecoder.cpp src/DataGenerator.cpp src/main.cpp
	$(CXX) $(CXXFLAGS) -pg -O2 $^ -o $@

test: tests/test_decoder.cpp src/MorseTree.cpp src/MorseDecoder.cpp
	$(CXX) $(CXXFLAGS) $^ -o run_tests && ./run_tests

clean:
	rm -f morse_prof run_tests gmon.out test_input.txt test_output.txt unit_in.txt unit_out.txt
