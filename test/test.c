#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include "sha256lib.h"


#define NUM_TESTCASES   4

int main()
{
    char *testcases[NUM_TESTCASES] = {
        "",
        "a",
        "abc",
        // 1000 * 'a'
        "aaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaaa",
    };

    WORD expected_hashes[NUM_TESTCASES][WORDS_IN_HASH] = {
        { 0xe3b0c442, 0x98fc1c14, 0x9afbf4c8, 0x996fb924,
          0x27ae41e4, 0x649b934c, 0xa495991b, 0x7852b855 },
        { 0xca978112, 0xca1bbdca, 0xfac231b3, 0x9a23dc4d,
          0xa786eff8, 0x147c4e72, 0xb9807785, 0xafee48bb },
        { 0xba7816bf, 0x8f01cfea, 0x414140de, 0x5dae2223,
          0xb00361a3, 0x96177a9c, 0xb410ff61, 0xf20015ad },
        { 0x41edece4, 0x2d63e8d9, 0xbf515a9b, 0xa6932e1c,
          0x20cbc9f5, 0xa5d13464, 0x5adb5db1, 0xb9737ea3 }
    };

    for (int tc=0; tc < NUM_TESTCASES; tc++) {
        BYTE *msg = malloc(strlen(testcases[tc]));
        memcpy(msg, testcases[tc], strlen(testcases[tc]));
        WORD *hash = malloc(BYTES_PER_HASH);
        sha256(msg, strlen(testcases[tc]), hash);
        
        bool passed = true;
        for (unsigned i=0; i < WORDS_IN_HASH; i++) {
            if (expected_hashes[tc][i] != hash[i]) {
                passed = false;
                break;
            }
        }

        if (passed) {
            printf("\033[32m[PASSED]\033[0m\tTestcase %d\n", tc);
        } else {
            printf("\033[31m[FAILED]\033[0m\tTestcase %d\n", tc);
        }
    }
}
