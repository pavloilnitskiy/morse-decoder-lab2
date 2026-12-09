#include "MorseTree.hpp"
#include <utility>
#include <vector>

static const std::vector<std::pair<std::string, char>> kLetters = {
    {".-", 'A'}, {"-...", 'B'}, {"-.-.", 'C'}, {"-..", 'D'}, {".", 'E'},
    {"..-.", 'F'}, {"--.", 'G'}, {"....", 'H'}, {"..", 'I'}, {".---", 'J'},
    {"-.-", 'K'}, {".-..", 'L'}, {"--", 'M'}, {"-.", 'N'}, {"---", 'O'},
    {".--.", 'P'}, {"--.-", 'Q'}, {".-.", 'R'}, {"...", 'S'}, {"-", 'T'},
    {"..-", 'U'}, {"...-", 'V'}, {".--", 'W'}, {"-..-", 'X'}, {"-.--", 'Y'},
    {"--..", 'Z'}
};

static const std::vector<std::pair<std::string, char>> kDigits = {
    {"-----", '0'}, {".----", '1'}, {"..---", '2'}, {"...--", '3'},
    {"....-", '4'}, {".....", '5'}, {"-....", '6'}, {"--...", '7'},
    {"---..", '8'}, {"----.", '9'}
};

MorseTree::MorseTree() : root_(std::make_unique<MorseNode>()) {
    populateLetters();
    populateDigits();
}

void MorseTree::populateLetters() {
    for (const auto& [code, ch] : kLetters) insert(code, ch);
}

void MorseTree::populateDigits() {
    for (const auto& [code, ch] : kDigits) insert(code, ch);
}

MorseNode* MorseTree::getOrCreateChild(MorseNode* node, char c) {
    auto& child = (c == '.') ? node->dot : node->dash;
    if (!child) child = std::make_unique<MorseNode>();
    return child.get();
}

void MorseTree::insert(const std::string& code, char symbol) {
    MorseNode* curr = root_.get();
    for (char c : code) curr = getOrCreateChild(curr, c);
    curr->symbol = symbol;
}

const MorseNode* MorseTree::step(const MorseNode* node, char c) const {
    if (c == '.') return node->dot.get();
    if (c == '-') return node->dash.get();
    return nullptr;
}

char MorseTree::decodeSymbol(const std::string& code) const {
    const MorseNode* curr = root_.get();
    for (char c : code) {
        curr = step(curr, c);
        if (!curr) return '?';
    }
    return curr->symbol ? curr->symbol : '?';
}
