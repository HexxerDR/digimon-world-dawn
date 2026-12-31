#include "types.h"
#include "arm9_d.h"

extern u8 *sub_0204F4FC();
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, void *);
extern void sub_0204b99c(u8, u16);
extern void sub_0204b934(u8, u16);
extern s32 g_arm9_0218EA0C[];
extern u8 g_arm9_021699E8[];

void func_arm9_0204F384(void)
{
    u8 *o = sub_0204F4FC();
    s32 p;
    u16 f;

    if (*(u16 *)o == 0) {
        return;
    }
    *(s16 *)(o + 8) = *(s16 *)(o + 8) - 1;
    if (*(s16 *)(o + 8) > 0) {
        return;
    }
    p = *(s32 *)(o + 0x14);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
    }
    p = *(s32 *)(o + 0x18);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
    }
    p = *(s32 *)(o + 0x1c);
    if (p != 0) {
        if (p != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)p);
    }
    f = *(u16 *)o;
    if ((f & 2) != 0) {
        if ((f & 4) != 0) {
            if ((f & 8) != 0) {
                sub_0204b99c(g_arm9_021699E8[1], *(u16 *)(o + 6));
            } else {
                sub_0204b99c(g_arm9_021699E8[3], *(u16 *)(o + 6));
            }
        } else if ((f & 8) != 0) {
            sub_0204b934(g_arm9_021699E8[2], *(u16 *)(o + 6));
        } else {
            sub_0204b934(g_arm9_021699E8[0], *(u16 *)(o + 6));
        }
    }
    *(u16 *)o = 0;
}
