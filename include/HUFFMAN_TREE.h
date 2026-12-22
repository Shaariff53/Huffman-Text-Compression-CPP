#pragma once

#include "NODE.h"
#include <string>
#include <queue>
#include <vector>
using namespace std;

class HuffmanTree {
private:
    HuffmanNode* root;
    unsigned int frequency_table[256];
    string huffman_codes[256];

    priority_queue<HuffmanNode*, vector<HuffmanNode*>, Compare_the_Nodes> min_heap;

    void count_frequency(const string& text);

    void build_huffman_tree();
    void generate_codes(HuffmanNode* node, const string& code);
    void delete_tree(HuffmanNode* node);

public:
    HuffmanTree();
    HuffmanTree(const HuffmanTree&) = delete;
    HuffmanTree& operator=(const HuffmanTree&) = delete;

    void build_tree(const string& text);

    string encode_text(const string& text);
    string decode_text(const string& encoded);

    void display_frequency_table() const;
    void display_huffman_codes() const;

    ~HuffmanTree();
};


