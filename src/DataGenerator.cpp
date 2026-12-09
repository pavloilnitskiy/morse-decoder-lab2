#include "DataGenerator.hpp"
#include <fstream>
#include <stdexcept>
#include <vector>

static const std::vector<std::string> kCodes = {
    ".-", "-...", "-.-.", "-..", ".", "..-.", "--.", "....", "..", ".---",
    "-.-", ".-..", "--", "-.", "---", ".--.", "--.-", ".-.", "...", "-",
    "..-", "...-", ".--", "-..-", "-.--", "--..", "-----", ".----", "..---",
    "...--", "....-", ".....", "-....", "--...", "---..", "----."
};

std::string DataGenerator::randomMorseWord(std::mt19937& gen) const {
    std::uniform_int_distribution<size_t> codeDist(0, kCodes.size() - 1);
    std::uniform_int_distribution<int> lenDist(3, 8);
    std::string word;
    int len = lenDist(gen);
    for (int i = 0; i < len; ++i) {
        if (i > 0) word += ' ';
        word += kCodes[codeDist(gen)];
    }
    return word;
}

std::string DataGenerator::randomMorseLine(std::mt19937& gen) const {
    std::string line;
    for (int i = 0; i < 10; ++i) {
        if (i > 0) line += " / ";
        line += randomMorseWord(gen);
    }
    return line;
}

void DataGenerator::generateFile(const std::string& path, size_t linesCount) const {
    std::ofstream out(path);
    if (!out) throw std::runtime_error("Cannot open file for writing");
    std::mt19937 gen(42);
    for (size_t i = 0; i < linesCount; ++i) {
        out << randomMorseLine(gen) << '\n';
    }
}
