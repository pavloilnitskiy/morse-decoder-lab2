#include "MorseDecoder.hpp"
#include <cassert>
#include <fstream>
#include <iostream>

void testSingleSymbols() {
    MorseTree tree;
    assert(tree.decodeSymbol(".-") == 'A');
    assert(tree.decodeSymbol("...") == 'S');
    assert(tree.decodeSymbol("---") == 'O');
    assert(tree.decodeSymbol("-----") == '0');
    assert(tree.decodeSymbol("----.") == '9');
}

void testWordsAndSpaces() {
    MorseDecoder dec;
    assert(dec.decodeLine(".... . .-.. .-.. ---") == "HELLO");
    assert(dec.decodeLine("... --- ... / .---- ..--- ...--") == "SOS 123");
}

void testUnknownAndEmpty() {
    MorseDecoder dec;
    assert(dec.decodeLine("") == "");
    assert(dec.decodeLine("........") == "?");
    assert(dec.decodeLine(".- / @@@") == "A ?");
}

void testFileDecoding() {
    std::ofstream out("unit_in.txt");
    out << ".... .. / - .... . .-. .\n";
    out.close();
    MorseDecoder dec;
    dec.decodeFile("unit_in.txt", "unit_out.txt");
    std::ifstream in("unit_out.txt");
    std::string line;
    std::getline(in, line);
    assert(line == "HI THERE");
}

int main() {
    testSingleSymbols();
    testWordsAndSpaces();
    testUnknownAndEmpty();
    testFileDecoding();
    std::cout << "All unit tests passed!\n";
    return 0;
}
