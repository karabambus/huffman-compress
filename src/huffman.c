#include "huffman.h"
#include <stdio.h>

void frequency_table(const unsigned char* data, size_t size, unsigned int* freq){
    
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        freq[i] = 0;
    }

    for (size_t i = 0; i < size; i++) {
        freq[data[i]]++;
    }
}

void print_frequency_table(const unsigned int* freq){
    for (size_t i = 0; i < BYTE_VALUES; i++) {
        if (freq[i] > 0) {
            printf("Byte value: %3zu Frequency: %u\n", i, freq[i]);
        }
    }
}