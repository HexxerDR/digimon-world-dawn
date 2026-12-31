#include "types.h"
#include "ov11_y.h"

extern u8 *g_022A91C0;

s32 sub_020824b8(u8 *);
void sub_022a75d8(u8 *, u8);
u32 sub_02080abc(void);
s32 sub_0202b828(s32);
void sub_0204bfa4(s32);
void sub_020677e0(void);
void func_021FD994(s32, s32, s32, s32);

void func_ov11_022A8A94(s32 a, s32 unused, u8 *p)
{
    s32 changed;
    s32 h;
    u8 *o;

    o = g_022A91C0;
    h = sub_020824b8(p);
    changed = 0;
    switch (a) {
    case 0:
        if (*(s16 *)(p + 0x50) != a) {
            *(s16 *)(p + 0x50) = a;
            changed = 1;
        }
        break;
    case 1:
        if (*(s16 *)(p + 0x50) != a) {
            *(s16 *)(p + 0x50) = a;
            changed = 1;
        }
        break;
    }
    if (changed == 1) {
        sub_022a75d8(o, *(s16 *)(p + 0x50));
    }
    if ((sub_02080abc() & 1) == 0 && sub_0202b828(h) == 0) {
        return;
    }
    switch (*(s16 *)(p + 0x50)) {
    case 0:
        sub_0204bfa4(1);
        sub_020677e0();
        *(s16 *)(o + 0x1c) = 0x401;
        func_021FD994(0, 1, 1, 0x40);
        break;
    case 1:
        sub_0204bfa4(1);
        sub_020677e0();
        *(s16 *)(o + 0x1c) = 0x2341;
        break;
    }
}
