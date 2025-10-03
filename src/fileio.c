#include <stdio.h>
#include <stdlib.h>
#include "utils.h"
#include "fileio.h"

unsigned char* readFile(const char* filename, size_t* size) {
    if (filename == NULL || size == NULL) {
        return NULL;
    }

    FILE* file = fopen(filename, "rb");
    if (!file) {
        print_error_with_file("Failed to open file for reading", filename);
        return NULL;
    }

    // Move to the end of the file to determine its size
    fseek(file, 0, SEEK_END);
    long fileSize = ftell(file);
    if (fileSize <= 0) {
        print_error_with_file("Failed to determine file size or file is empty", filename);
        fclose(file);
        return NULL;
    }

    fseek(file, 0, SEEK_SET); // Reset to the beginning of the file

    unsigned char* buffer = (unsigned char*)malloc((size_t)fileSize);
    if (!buffer) {
        print_error("Memory allocation failed");
        fclose(file);
        return NULL;
    }

    size_t bytesRead = fread(buffer, 1, (size_t)fileSize, file);
    if (bytesRead != (size_t)fileSize) {
        print_error_with_file("Failed to read the entire file", filename);
        free(buffer);
        fclose(file);
        return NULL;
    }

    fclose(file);
    *size = (size_t)fileSize;
    return buffer;
}

int writeFile(const char* filename, const unsigned char* data, int size){
    if (filename == NULL || data == NULL || size <= 0) {
        return -1; // Invalid parameters
    }

    FILE* file = fopen(filename, "wb");
    if (!file) {
        print_error_with_file("Failed to open file for writing", filename);
        return -1;
    }

    size_t bytesWritten = fwrite(data, 1, (size_t)size, file);
    if (bytesWritten != (size_t)size) {
        print_error_with_file("Failed to write the entire data to file", filename);
        fclose(file);
        return -1;
    }

    fclose(file);
    return 0; // Success
}