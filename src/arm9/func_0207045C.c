#include "types.h"
#include "arm9_cb.h"

extern void sub_02051BC4(u8 *);

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x3c];
    s16 h3e;
    s16 h40;
    u8 pad42[0x24];
    s16 h66;
    s16 h68;
    u8 pad6a[0x12];
} Rec7C;

extern Rec7C g_arm9_0217EBE0[];

void func_arm9_0207045C(s16 idx)
{
    Rec7C *r = &g_arm9_0217EBE0[idx];
    if (!(r->b1 & 1)) {
        return;
    }
    if (r->h3e != 0 && r->h40 != 0) {
        sub_02051BC4((u8 *)r + 0x2c);
        sub_0201A154((u8 *)r + 0x2c, 0, 0x28);
    }
    if (r->h66 != 0 && r->h68 != 0) {
        sub_02051BC4((u8 *)r + 0x54);
        sub_0201A154((u8 *)r + 0x54, 0, 0x28);
    }
    sub_0201A154((u8 *)r, 0, 0x7c);
}
