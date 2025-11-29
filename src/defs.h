#ifndef DEFS_H
#define DEFS_H

#include <stdint.h>


/// typedef
typedef unsigned char BYTE;
typedef uint32_t WORD;

/// #define
#define BITS_PER_WORD   (sizeof(WORD)*8)

#define BITS_PER_BLOCK  512
#define BYTES_PER_BLOCK (BITS_PER_BLOCK/8)
#define BITS_PER_HASH   256
#define BYTES_PER_HASH  (BITS_PER_HASH/8)

#define WORDS_IN_HASH   (BITS_PER_HASH/BITS_PER_WORD)
#define WORDS_IN_MSG_SCHEDULE   64

/// Constants
extern const WORD K[];

#endif
