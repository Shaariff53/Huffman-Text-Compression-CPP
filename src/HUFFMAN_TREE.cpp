#include "HUFFMAN_TREE.h"
#include <iostream>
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
    for (int i = 0; i < 256; i++)
        frequency_table[i] = 0;

    for (unsigned char ch : text)
        frequency_table[ch]++;
}

void HuffmanTree::build_tree(const string& text) {
    // Discard any tree and codes left over from a previous call.
    delete_tree(root);
    root = nullptr;
    for (string& code : huffman_codes)
        code.clear();

    count_frequency(text);

    // clear previous heap
    while (!min_heap.empty())
        min_heap.pop();

    build_huffman_tree();
    // A single distinct character gives a one-node tree, which still needs a code.
    if (root && root->is_leaf())
        huffman_codes[(unsigned char)root->data] = "0";
    else
        generate_codes(root, "");
}

void HuffmanTree::build_huffman_tree() {
    for (int i = 0; i < 256; i++) {
        if (frequency_table[i] > 0) {
            HuffmanNode* node = new HuffmanNode((char)i, frequency_table[i]);
            min_heap.push(node);
        }
    }

    if (min_heap.empty()) return;

    while (min_heap.size() > 1) {
        HuffmanNode* left = min_heap.top(); min_heap.pop();
        HuffmanNode* right = min_heap.top(); min_heap.pop();

        HuffmanNode* parent = new HuffmanNode('\0', left->frequency + right->frequency);
        parent->left = left;
        parent->right = right;

        min_heap.push(parent);
    }

    root = min_heap.top();
    min_heap.pop();
}

void HuffmanTree::generate_codes(HuffmanNode* node, const string& code) {
    if (!node) return;
    if (node->is_leaf()) {
        huffman_codes[(unsigned char)node->data] = code;
        return;
    }
    generate_codes(node->left, code + "0");
    generate_codes(node->right, code + "1");
}

string HuffmanTree::encode_text(const string& text) {
    string encoded;
    for (unsigned char ch : text)
        encoded += huffman_codes[ch];
    return encoded;
}

string HuffmanTree::decode_text(const string& encoded) {
    string decoded = "";
    if (!root) return decoded;
    if (root->is_leaf()) return string(encoded.size(), root->data);

    HuffmanNode* curr = root;

    for (char bit : encoded) {
        if (bit == '0') curr = curr->left;
        else curr = curr->right;

        if (curr->is_leaf()) {
            decoded += curr->data;
            curr = root;
        }
    }

    return decoded;
}

void HuffmanTree::delete_tree(HuffmanNode* node) {
    if (!node) return;
    delete_tree(node->left);
    delete_tree(node->right);
    delete node;
}

void HuffmanTree::display_frequency_table() const {
    for (int i = 0; i < 256; i++) {
        if (frequency_table[i] > 0)
            cout << (char)i << " : " << frequency_table[i] << endl;
    }
}

void HuffmanTree::display_huffman_codes() const {
    for (int i = 0; i < 256; i++) {
        if (huffman_codes[i] != "")
            cout << (char)i << " : " << huffman_codes[i] << endl;
    }
}
