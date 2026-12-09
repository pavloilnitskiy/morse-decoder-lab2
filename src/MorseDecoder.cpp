#include "MorseDecoder.hpp"
#include <fstream>
#include <sstream>
#include <stdexcept>

void MorseDecoder::processToken(const std::string& token, std::string& result) const {
    if (token == "/") {
        result.push_back(' ');
        return;
    }
    result.push_back(tree_.decodeSymbol(token));
}

std::string MorseDecoder::decodeLine(const std::string& line) const {
    std::istringstream iss(line);
    std::string token, result;
    while (iss >> token) processToken(token, result);
    return result;
}

void MorseDecoder::decodeFile(const std::string& inPath, const std::string& outPath) const {
    std::ifstream in(inPath);
    std::ofstream out(outPath);
    if (!in || !out) throw std::runtime_error("File error");
    std::string line;
    while (std::getline(in, line)) out << decodeLine(line) << '\n';
}
