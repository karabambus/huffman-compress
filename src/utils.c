#include <stdio.h>
#include <stddef.h>
#include "utils.h"

void print_error(const char *message) {
    if (message != NULL) {
        fprintf(stderr, "Error: %s\n", message);
    }
}

void print_error_with_file(const char *message, const char *filename) {
    if (message != NULL && filename != NULL) {
        fprintf(stderr, "Error: %s: %s\n", message, filename);
    }
}

// int validate_input_file(const char *filename) {
//     if (filename == NULL) {
//         return 0; // Invalid
//     }

//     //open for reading
//     FILE *file = fopen(filename, "r");
//     if(file == NULL) {
//         perror("Error opening file");
//         return 0; // Invalid
//     }
//     fclose(file);
//     return 1; // Valid
// }