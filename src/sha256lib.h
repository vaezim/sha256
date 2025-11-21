#ifndef SHA256LIB_H
#define SHA256LIB_H

#include <stddef.h>
#include "defs.h"


WORD ROTL(WORD w, int n);
WORD ROTR(WORD w, int n);
WORD SHR(WORD w, int n);
WORD Ch(WORD x, WORD y, WORD z);
WORD Maj(WORD x, WORD y, WORD z);
WORD Sigma0(WORD x);
WORD Sigma1(WORD x);
WORD sigma0(WORD x);
WORD sigma1(WORD x);

void sha256(BYTE *msg, size_t msg_size, WORD *msg_hash);

void print_error(const char *msg);
void print_warning(const char *msg);

#endif
