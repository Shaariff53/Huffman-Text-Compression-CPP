#include "FileHandling.h"
#include <iostream>
using namespace std;

FileHandler::FileHandler(const string& input, const string& encoded, const string& decoded)
    : input_file(input), encoded_file(encoded), decoded_file(decoded) {
}

string FileHandler::read_input_file() {
    ifstream file(input_file);
    if (!file.is_open()) return "";

    string text((istreambuf_iterator<char>(file)), istreambuf_iterator<char>());
    file.close();
    return text;
}

void FileHandler::write_encoded_file(const string& encoded) {
    ofstream file(encoded_file, ios::binary);
    if (!file.is_open()) {
        cout << "Error writing encoded file!\n";
        return;
    }
    file << encoded;
    file.close();
}

void FileHandler::write_decoded_file(const string& decoded) {
    ofstream file(decoded_file);
    if (!file.is_open()) {
        cout << "Error writing decoded file!\n";
        return;
    }
    file << decoded;
    file.close();
}

long FileHandler::get_file_size(const string& filename) {
    ifstream file(filename, ios::binary | ios::ate);
    if (!file.is_open()) return 0;
    return file.tellg();
}

void FileHandler::display_compression_stats(const string& original_text,const string& encoded_text) const {
    long original_size = original_text.size() * 8;
    long encoded_size = encoded_text.size();

    cout << "\n--- COMPRESSION STATS ---\n";
    cout << "Original size (bits): " << original_size << endl;
    cout << "Encoded size (bits):  " << encoded_size << endl;

    if (original_size > 0) {
        double ratio = (double)encoded_size / original_size * 100.0;
        cout << "Compression Ratio: " << ratio << "%\n";
    }
}
