#ifndef HUFFMAN_COMPRESSOR_H
#define HUFFMAN_COMPRESSOR_H

#include <iostream>
#include <fstream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

struct HuffmanNode {
    char data;
    unsigned int frequency;
    HuffmanNode* left;
    HuffmanNode* right;

    HuffmanNode(char ch = '\0', unsigned int freq = 0)
        : data(ch), frequency(freq), left(nullptr), right(nullptr) {
    }

    inline bool is_leaf() const {
        return (left == nullptr && right == nullptr);
    }
};

struct CompareNode {
    inline bool operator()(const HuffmanNode* a, const HuffmanNode* b) const {
        return a->frequency > b->frequency;
    }
};

class HuffmanCompressor {
private:
    unsigned int frequency_table[256];
    string huffman_codes[256];
    HuffmanNode* root;
    priority_queue<HuffmanNode*, vector<HuffmanNode*>, CompareNode> min_heap;

    string input_file;
    string encoded_file;
    string decoded_file;

    string original_text;
    string encoded_text;

    void count_frequency(const string& text);
    void build_huffman_tree();
    void generate_codes(HuffmanNode* node, const string& code);
    void delete_tree(HuffmanNode* node);

    string encode_text(const string& text);
    string decode_text(const string& encoded);

    void sort_frequency_table();
    long get_file_size(const string& filename);

public:
    HuffmanCompressor(const string& input, const string& encoded, const string& decoded);
    ~HuffmanCompressor();

    string read_input_file();
    void write_encoded_file(const string& encoded);
    void write_decoded_file(const string& decoded);

    void compress();
    void decompress();

    void display_frequency_table() const;
    void display_huffman_codes() const;
    void display_compression_statistics() const;

    void show_menu();
};

#endif ya sabsa best hein efficent bhi hein
