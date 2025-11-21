/**
 * Implementation of SHA256 secure hash standard
 * Reference 1: https://nvlpubs.nist.gov/nistpubs/FIPS/NIST.FIPS.180-4.pdf
 * Reference 2: https://datatracker.ietf.org/doc/html/rfc6234 
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sha256lib.h"


void print_help();

int main(int argc, char *argv[])
{
    if (argc != 2) {
        print_help();
        return 1;
    }
    BYTE *msg = malloc(strlen(argv[1]));
    if (!msg) {
        print_error("Failed to allocate memory to copy message.");
        return 2;
    }
    memcpy(msg, argv[1], strlen(argv[1]));

    WORD *msg_hash = malloc(BYTES_PER_HASH); // 256 bits
    sha256(msg, strlen(argv[1]), msg_hash);
    
    for (unsigned i=0; i < BITS_PER_HASH/BITS_PER_WORD; i++) {
        printf("%08x", msg_hash[i]);
    }
    printf("\n");
    free(msg);
    free(msg_hash);
    return 0;
}

void print_help()
{
    printf("Usage: sha256 <message>\n");
}
