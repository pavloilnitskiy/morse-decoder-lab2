#pragma once
#include "MorseTree.hpp"
#include <string>

class MorseDecoder {
public:
    std::string decodeLine(const std::string& line) const;
    void decodeFile(const std::string& inPath, const std::string& outPath) const;

private:
    MorseTree tree_;
    void processToken(const std::string& token, std::string& result) const;
};
