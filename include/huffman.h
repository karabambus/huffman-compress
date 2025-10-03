#ifndef HUFFMAN_H
#define HUFFMAN_H
#include <stddef.h>

#define BYTE_VALUES 256

void frequency_table(const unsigned char* data, size_t size, unsigned int* freq);
void print_frequency_table(const unsigned int* freq);


#endif // HUFFMAN_H