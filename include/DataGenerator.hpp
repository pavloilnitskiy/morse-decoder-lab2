#pragma once
#include <random>
#include <string>

class DataGenerator {
public:
    void generateFile(const std::string& path, size_t linesCount) const;

private:
    std::string randomMorseWord(std::mt19937& gen) const;
    std::string randomMorseLine(std::mt19937& gen) const;
};
