#include "types.h"

/* ov04_021FC07C: build a 32-byte challenge string (printable, parity-mixed), seeded from the current time. */
extern u8 data_0212CC08[];
extern u8 data_0212CC10[];

void sub_02019ad4(void *, void *, s32, s32);
s32 sub_020b1c18(void);
void sub_0201c6d0(s32);
s32 sub_0201c69c(void);

u8 *func_arm9_020BDA38(u8 *buffer)
{
    s32 i;
    s32 oddmode;

    if (buffer == 0) {
        sub_02019ad4(data_0212CC08, data_0212CC10, 0, 0x2b);
    }
    sub_0201c6d0(sub_020b1c18());
    buffer[0] = 33 + sub_0201c69c() % 93;
    oddmode = 0;
    for (i = 1; i < 32; i++) {
        oddmode = (buffer[i - 1] & 1) ^ (i & 1) ^ oddmode ^ (buffer[0] & 1) ^
                  ((buffer[0] < 0x4f) ? 1 : 0) ^ ((buffer[i - 1] < buffer[0]) ? 1 : 0);
        buffer[i] = 33 + sub_0201c69c() % 93;
        if ((oddmode && (buffer[i] & 1) == 0) || (!oddmode && (buffer[i] & 1) == 1)) {
            buffer[i]++;
        }
    }
    return buffer;
}
