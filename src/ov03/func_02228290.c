#include "types.h"

/* Thumb, CodeWarrior 1.2/sp2 family. CRC-32 update over len bytes; builds the table first when init is 0. */
void func_02228254(void *unused, u32 *table);

u32 func_ov03_02228290(u32 crc, const u8 *data, s32 len, s32 init, u32 *table) {
    s32 i;
    if (init == 0) {
        func_02228254((void *)init, table);
    }
    for (i = 0; i < len; i++) {
        crc = (crc >> 8) ^ table[(crc ^ data[i]) & 0xFF];
    }
    return crc;
}
