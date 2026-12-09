#pragma once
#include <memory>
#include <string>

struct MorseNode {
    char symbol = '\0';
    std::unique_ptr<MorseNode> dot;
    std::unique_ptr<MorseNode> dash;
};

class MorseTree {
public:
    MorseTree();
    char decodeSymbol(const std::string& code) const;

private:
    std::unique_ptr<MorseNode> root_;
    void populateLetters();
    void populateDigits();
    void insert(const std::string& code, char symbol);
    MorseNode* getOrCreateChild(MorseNode* node, char c);
    const MorseNode* step(const MorseNode* node, char c) const;
};
