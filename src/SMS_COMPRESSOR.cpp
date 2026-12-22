#include "SMS_COMPRESSOR.h"
#include <iostream>
using namespace std;

SMS_Compressor::SMS_Compressor(const string& input, const string& encoded, const string& decoded)
    : file_handler(input, encoded, decoded) {
}

void SMS_Compressor::compress() {
    original_text = file_handler.read_input_file();
    if (original_text.empty()) {
        cout << "Input file is empty or not found!\n";
        return;
    }

    tree.build_tree(original_text);
    encoded_text = tree.encode_text(original_text);

    file_handler.write_encoded_file(encoded_text);
    file_handler.display_compression_stats(original_text, encoded_text);

    cout << "Compression successful!\n";
}

void SMS_Compressor::decompress() {
    if (original_text.empty()) {
        cout << "Compress a file first: the Huffman tree is kept in memory only.\n";
        return;
    }

    ifstream file("encoded.txt");
    if (!file.is_open()) {
        cout << "Encoded file is missing!\n";
        return;
    }

    string encoded((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();

    string decoded = tree.decode_text(encoded);
    file_handler.write_decoded_file(decoded);

    cout << "Decompression complete!\n";
}

void SMS_Compressor::show_menu() {
    int choice;

    do {
        cout << "\n--- SMS COMPRESSOR MENU ---\n";
        cout << "1. Compress\n";
        cout << "2. Decompress\n";
        cout << "3. Exit\n";
        cout << "Enter your choice: ";
        if (!(cin >> choice)) break;

        switch (choice) {
        case 1: compress(); break;
        case 2: decompress(); break;
        case 3: cout << "Exiting...\n"; break;
        default: cout << "Invalid option!\n";
        }
    } while (choice != 3);
}
