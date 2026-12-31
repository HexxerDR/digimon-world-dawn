#include "types.h"

void func_ov03_02228254(void *unused, u32 *table) {
    u32 r;
    s32 i;
    s32 j;
    u32 poly;

    poly = 0xEDB88320;
    for (i = 0; i < 256; i++) {
        r = i;
        for (j = 0; j < 8; j++) {
            if (r & 1) {
                r = (r >> 1) ^ poly;
            } else {
                r >>= 1;
            }
        }
        table[i] = r;
    }
}
