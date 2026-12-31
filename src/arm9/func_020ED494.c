#include "types.h"

typedef struct {
    u8 pad0[0x64];
    u32 w64;
} P020ED494;

extern s32 sub_020ed574(P020ED494 *);
extern s32 sub_020ed618(P020ED494 *);
extern s32 sub_020ed658(P020ED494 *);
extern s32 sub_020ed698(P020ED494 *);
extern s32 sub_020ed72c(P020ED494 *);
extern s32 sub_020ed7c0(P020ED494 *);

s32 func_arm9_020ED494(P020ED494 *p)
{
    if (sub_020ed574(p) != 0) {
        switch (p->w64) {
        case 1:
            return 0x165;
        case 2:
        case 3:
        case 4:
        case 5:
            return 0x166;
        case 6:
            return 0x167;
        default:
            return 0x165;
        }
    }
    if (sub_020ed618(p) != 0) {
        return 0x174;
    }
    if (sub_020ed658(p) != 0) {
        return 0x173;
    }
    if (sub_020ed698(p) != 0) {
        return 0x175;
    }
    if (sub_020ed72c(p) != 0) {
        return 0x176;
    }
    if (sub_020ed7c0(p) != 0) {
        return 0x170;
    }
    return -1;
}
