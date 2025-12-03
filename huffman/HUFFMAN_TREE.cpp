#include "SMS_COMPRESSOR.h"
#include "HUFFMAN_TREE.h"
#include <iostream>
#include <fstream>
#include <queue>
#include <string>
#include <vector>
using namespace std;

HuffmanTree::HuffmanTree() : root(nullptr) {
    for (int i = 0; i < 256; i++) {
        frequency_table[i] = 0;
        huffman_codes[i] = "";
    }
}

HuffmanTree::~HuffmanTree() {
    delete_tree(root);
}

void HuffmanTree::count_frequency(const string& text) {
    for (int i = 0; i < 256; i++) {
        frequency_table[i] = 0;
    }
    for (char ch : text) {
        frequency_table[(unsigned char)ch]++;
    }
}

void HuffmanTree::build_huffman_tree() {
    for (int i = 0; i < 256; i++) {
        if (frequency_table[i] > 0) {
            HuffmanNode* node = new HuffmanNode((char)i, frequency_table[i]);
            min_heap.push(node);
        }
    }
    while (min_heap.size() > 1) {
        HuffmanNode* left = min_heap.top();
        min_heap.pop();
        HuffmanNode* right = min_heap.top();
        min_heap.pop();
        int combinedFreq = left->frequency + right->frequency;
        HuffmanNode* parent = new HuffmanNode('\0', combinedFreq);
        parent->left = left;
        parent->right = right;
        min_heap.push(parent);
    }
    if (!min_heap.empty()) {
        root = min_heap.top();
        min_heap.pop();
    }
}

void HuffmanTree::generate_codes(HuffmanNode* node, const string& code) {
    if (node == nullptr) return;
    if (node->is_leaf()) {
        huffman_codes[(unsigned char)node->data] = code;
        return;
    }
    generate_codes(node->left, code + "0");
    generate_codes(node->right, code + "1");
}

void HuffmanTree::delete_tree(HuffmanNode* node) {
    if (node == nullptr) return;
    delete_tree(node->left);
    delete_tree(node->right);
    delete node;
}

string HuffmanTree::encode_text(const string& text) {
    string binary_encoded = "";
    for (char ch : text) {
        binary_encoded += huffman_codes[(unsigned char)ch];
    }
    return binary_encoded;
}

