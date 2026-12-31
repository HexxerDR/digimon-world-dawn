#include "types.h"

extern u16 *sub_0204d81c(s32);
extern u16 *sub_0204d82c(s32);
extern void sub_0204ca6c(s32, s32, s16, void *);
extern void sub_0204c1fc(void);
extern void sub_0204c214(void);

#define PAIR(G, v1, v2, o1, o2) \
    { \
        sub_0204ca6c(v1, 1, 0x20, G((o1))); \
        sub_0204ca6c(v2, 1, 0x20, G((o2))); \
    }

void func_arm9_02073524(s32 a, s32 b, s32 c, s32 d, s32 e, s32 f, s32 g, u8 h)
{
    if (h == 0) {
        if (a == 0) {
            if (b) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d81c, 0x31f, 0x115f, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        } else {
            if (b) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d81c, 0x7f46, 0x7d00, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        }
        sub_0204c1fc();
    } else {
        if (a == 0) {
            if (b) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d82c, 0x31f, 0x115f, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        } else {
            if (b) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 6 + 0x900, (g << 4) + 7 + 0x900)
            if (c) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0x108 + 0x800, (g << 4) + 9 + 0x900)
            if (d) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0xa + 0x900, (g << 4) + 0xb + 0x900)
            if (e) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0x10c + 0x800, (g << 4) + 0xd + 0x900)
            if (f) PAIR(sub_0204d82c, 0x7f46, 0x7d00, (g << 4) + 0xe + 0x900, (g << 4) + 0xf + 0x900)
        }
        sub_0204c214();
    }
}
