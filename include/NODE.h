


#pragma once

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

// Orders std::priority_queue as a min-heap (lowest frequency on top).
struct Compare_the_Nodes {
    inline bool operator()(const HuffmanNode* a, const HuffmanNode* b) const {
        return a->frequency > b->frequency;
    }
};


