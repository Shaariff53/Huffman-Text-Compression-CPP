#ifndef FILE_HANDLER_H
#define FILE_HANDLER_H

#include <string>
#include <fstream>
using namespace std;

class FileHandler {
private:
    string input_file;
    string encoded_file;
    string decoded_file;

    long get_file_size(const string& filename);

public:
    FileHandler(const string& input, const string& encoded, const string& decoded);

    string read_input_file();
    void write_encoded_file(const string& encoded);
    void write_decoded_file(const string& decoded);
    void display_compression_stats(const string& original_text,
        const string& encoded_text) const;
};

#endif