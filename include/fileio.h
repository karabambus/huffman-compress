#ifndef FILEIO_H
#define FILEIO_H
#include <stddef.h>

unsigned char* readFile(const char* filename, size_t* size);
int writeFile(const char* filename, const unsigned char* data, int size);

#endif // FILEIO_H