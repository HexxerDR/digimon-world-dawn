#include "types.h"

extern s32 g_arm9_0218EA0C[];
extern s32 g_arm9_021FA8E4[];

void *sub_0208245c(void);
void sub_020807cc(void);
void sub_020c6d28(s32, void *);
void sub_020cf6bc(s32);
void sub_0204f99c(s32);
void sub_0204f384(s32);
void sub_0204e864(u8 *, u8 *);
void sub_0204a984(u8, s32, s32, s32, s32, s32);

void func_arm9_020E9804(void)
{
    u8 *p;
    s32 r5;
    u8 a8;
    u8 a9;

    p = sub_0208245c();
    r5 = *(s32 *)(p + 0x54);
    if (r5 != 0) {
        if (r5 != 0) {
            sub_020807cc();
        }
        sub_020c6d28(g_arm9_0218EA0C[0], (void *)r5);
        *(s32 *)(p + 0x54) = 0;
    }
    if (*(s32 *)(p + 0x50) >= 0) {
        sub_020cf6bc(*(s32 *)(p + 0x50));
        *(s32 *)(p + 0x50) = -1;
    }
    if (p[0x4d] != 0xff) {
        sub_0204f99c(p[0x4d]);
        p[0x4d] = 0xff;
    }
    if (p[0x4e] != 0xff) {
        sub_0204f99c(p[0x4e]);
        p[0x4e] = 0xff;
    }
    if (p[0x4f] != 0xff) {
        sub_0204f99c(p[0x4f]);
        p[0x4f] = 0xff;
    }
    if (*(s8 *)(p + 0x4c) >= 0) {
        sub_0204f384(*(s8 *)(p + 0x4c));
        *(s8 *)(p + 0x4c) = -1;
    }
    sub_0204e864(&a8, &a9);
    sub_0204a984(a9, 0, 0, 0x20, 0x18, 0);
    g_arm9_021FA8E4[0] = 0;
}
