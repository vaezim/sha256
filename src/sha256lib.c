#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "sha256lib.h"


WORD ROTL(WORD x, int n)
{
    // 0 <= n < BITS_PER_WORD
    return (x << n) | (x >> (BITS_PER_WORD - n));
}

WORD ROTR(WORD x, int n)
{
    // 0 <= n < BITS_PER_WORD
    return (x >> n) | (x << (BITS_PER_WORD - n));
}

WORD SHR(WORD x, int n)
{
    return x >> n;
}

WORD Ch(WORD x, WORD y, WORD z)
{
    return (x & y) ^ (~x & z);
}

WORD Maj(WORD x, WORD y, WORD z)
{
    return (x & y) ^ (x & z) ^ (y & z);
}

WORD Sigma0(WORD x)
{
    return ROTR(x, 2) ^ ROTR(x, 13) ^ ROTR(x, 22);
}

WORD Sigma1(WORD x)
{    
    return ROTR(x, 6) ^ ROTR(x, 11) ^ ROTR(x, 25);
}

WORD sigma0(WORD x)
{
    return ROTR(x, 7) ^ ROTR(x, 18) ^ SHR(x, 3);
}

WORD sigma1(WORD x)
{
    return ROTR(x, 17) ^ ROTR(x, 19) ^ SHR(x, 10);    
}

void sha256(BYTE *msg, size_t l /* msg_size_bytes */, WORD *msg_hash)
{
    // Find k >= 0 such that (l*8+1+k) mod 512 = 448
    size_t k;
    size_t l_bits = l*8;
    size_t l_bits_mod512 = l_bits % BITS_PER_BLOCK;
    size_t rhs = BITS_PER_BLOCK - 64; // 448

    if (l_bits_mod512 + 1 <= rhs) {
        k = rhs - (l_bits_mod512 + 1);
    } else {
        k = BITS_PER_BLOCK - (l_bits_mod512 + 1 - rhs);
    }

    // Padded message size: l bytes + 1 bit(1) + k bits(all zeros) + 64 bits(l in binary)
    size_t padded_msg_size = l + (1 + k + 64)/8; // bytes
    BYTE padded_msg[padded_msg_size];
    memset(padded_msg, 0, padded_msg_size);
    memcpy(padded_msg, msg, l);
    padded_msg[l] = 0b10000000;
    uint64_t l64 = __builtin_bswap64((uint64_t)l_bits); // little-endian to big-endian
    for (unsigned i=0; i < 8; i++) {
        BYTE byte = (l64 >> i*8) & 0xff;
        padded_msg[padded_msg_size - 8 + i] = byte;
    }
    
    // Initial values of hash
    WORD H[WORDS_IN_HASH] = {
        0x6a09e667, 0xbb67ae85, 0x3c6ef372, 0xa54ff53a,
        0x510e527f, 0x9b05688c, 0x1f83d9ab, 0x5be0cd19
    };
    
    // The padded msg is parsed in blocks of 512 bits
    size_t num_blocks = padded_msg_size / BYTES_PER_BLOCK;
    for (unsigned block_idx=0; block_idx < num_blocks; block_idx++) {
        WORD block[BYTES_PER_BLOCK/sizeof(WORD)] = {0};
        memcpy(block, padded_msg + block_idx*BYTES_PER_BLOCK, BYTES_PER_BLOCK); // copied in little-endian
    
        // Block must be big-endian
        const size_t words_per_block = BYTES_PER_BLOCK/sizeof(WORD);
        for (unsigned i=0; i < words_per_block; i++) {
            block[i] = __builtin_bswap32(block[i]);
        }
        
        // Prepare the msg schedule W_t
        WORD W[WORDS_IN_MSG_SCHEDULE] = {0};
        for (unsigned t=0; t < WORDS_IN_MSG_SCHEDULE; t++) {
            W[t] = (t <= 15) ? block[t] : sigma1(W[t-2]) + W[t-7] + sigma0(W[t-15]) + W[t-16];
        }
        
        // Initialize 8 working variables
        WORD a=H[0], b=H[1], c=H[2], d=H[3],
             e=H[4], f=H[5], g=H[6], h=H[7];
        for (unsigned t=0; t < WORDS_IN_MSG_SCHEDULE; t++) {
            WORD T1 = h + Sigma1(e) + Ch(e,f,g) + K[t] + W[t];
            WORD T2 = Sigma0(a) + Maj(a,b,c);
            h = g; g = f; f = e; e = d+T1;
            d = c; c = b; b = a; a = T1+T2;
        }
        H[0] += a; H[1] += b; H[2] += c; H[3] += d;
        H[4] += e; H[5] += f; H[6] += g; H[7] += h;
    }
    
    // Final hash is H0|H1|...|H7 (concatenation)
    memcpy(msg_hash, H, BYTES_PER_HASH);
}

void print_error(const char *msg)
{
    printf("\033[31m%s\033[0m\n", msg);
}

void print_warning(const char *msg)
{
    printf("\033[33m%s\033[0m\n", msg);
}

