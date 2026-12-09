#include "DataGenerator.hpp"
#include "MorseDecoder.hpp"
#include <chrono>
#include <iostream>
#include <string>

void runBenchmark(size_t lines, int repeats) {
    DataGenerator gen;
    gen.generateFile("test_input.txt", lines);
    MorseDecoder decoder;
    auto start = std::chrono::steady_clock::now();
    for (int i = 0; i < repeats; ++i) decoder.decodeFile("test_input.txt", "test_output.txt");
    auto end = std::chrono::steady_clock::now();
    double sec = std::chrono::duration<double>(end - start).count();
    std::cout << "Done in " << sec << " seconds (" << sec / 60.0 << " min)\n";
}

int main(int argc, char* argv[]) {
    if (argc < 2) {
        std::cout << "Usage: ./morse_prof <lines> <repeats>\n";
        return 1;
    }
    size_t lines = std::stoull(argv[1]);
    int repeats = (argc >= 3) ? std::stoi(argv[2]) : 1;
    runBenchmark(lines, repeats);
    return 0;
}
