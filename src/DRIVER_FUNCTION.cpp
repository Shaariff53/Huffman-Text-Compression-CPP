#include "SMS_COMPRESSOR.h"
#include <iostream>
using namespace std;

int main() {
    SMS_Compressor compressor("original_text.txt", "encoded.txt", "decoded.txt");
    compressor.show_menu();
    
    return 0;
}



