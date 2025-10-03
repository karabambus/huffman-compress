#define _GNU_SOURCE
#include <stdio.h>
#include <stdlib.h>
#include <unistd.h>

#include "utils.h"
#include "fileio.h"
#include "huffman.h"

extern int optind;


void print_usage(char *argv0)
{
    fprintf(stderr, "Usage: %s [-c|-d] input_file output_file\n", argv0);
    fprintf(stderr, "  -c : Compress the input file\n");
    fprintf(stderr, "  -d : Decompress the input file\n");
}

int main(int argc, char *argv[]) {
    // 1. Parse command line arguments
    int opt = 1;
    int compress_mode = -1; // -1 = not set 1 for compress, 0 for decompress
    while ((opt = getopt(argc, argv, "cd")) != -1) {
        switch (opt) {
            case 'c':
                compress_mode = 1;
                // Validate input/output files
                break;
            case 'd':
                compress_mode = 0;
                break;
            default:
                print_usage(argv[0]);
                return 1; // Error
        }
    }

    if (optind + 2 != argc) {
        print_usage(argv[0]);
        return 1; // Error
    }

    char *input_file = argv[optind];
    char *output_file = argv[optind + 1];
    
    
    if (compress_mode == -1) {
        print_usage(argv[0]);
        return 1; // Error
 
    }

    if (compress_mode) {
        // Call compress_file(input_file, output_file);
        // lets do test read
        size_t size;
        unsigned char *buffer = readFile(input_file, &size);
        if (!buffer) {
            print_error_with_file("Failed to read input file", input_file);
            return 1; // Error
        }
        printf("Read %zu bytes from %s\n", size, input_file);

        // Frequency table test
        unsigned int freq[BYTE_VALUES];
        frequency_table(buffer, size, freq);
        print_frequency_table(freq);

        free(buffer);
    } else {
        // Call decompress_file(input_file, output_file);
        //test read
        int result = writeFile(output_file, (unsigned char *)"Test data", 9);
        if (result != 0) return 1; // Error
        printf("Wrote test data to %s\n", output_file);
    }

    

    // 2. Validate input file exists
    // 3. Call compress_file() or decompress_file()
    // 4. Handle errors and return appropriate exit code
    return 0;
}