#ifndef SMS_COMPRESSOR_H
#define SMS_COMPRESSOR_H

#include "HUFFMAN_TREE.h"
#include "FileHandling.h"
#include <string>
using namespace std;

class SMS_Compressor {
private:
    HuffmanTree tree;
    FileHandler file_handler;
    string original_text;
    string encoded_text;

public:
    SMS_Compressor(const string& input, const string& encoded, const string& decoded);

    void compress();
    void decompress();
    void show_menu();
};

#endif