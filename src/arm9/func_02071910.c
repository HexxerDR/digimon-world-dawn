#include "types.h"
#include "arm9_cb.h"

extern void sub_02051BC4(u8 *);

typedef struct {
    u8 b0;
    u8 b1;
    u8 pad2[0x28];
    s16 h2a;
    s16 h2c;
    u8 pad2e[0x24];
    s16 h52;
    s16 h54;
    u8 pad56[0x12];
} Rec68;

extern Rec68 g_arm9_0217EB0C[];

void func_arm9_02071910(s16 idx)
{
    Rec68 *r = &g_arm9_0217EB0C[idx];
    if (!(r->b1 & 1)) {
        return;
    }
    if (r->h2a != 0 && r->h2c != 0) {
        sub_02051BC4((u8 *)r + 0x18);
        sub_0201A154((u8 *)r + 0x18, 0, 0x28);
    }
    if (r->h52 != 0 && r->h54 != 0) {
        sub_02051BC4((u8 *)r + 0x40);
        sub_0201A154((u8 *)r + 0x40, 0, 0x28);
    }
    sub_0201A154((u8 *)r, 0, 0x68);
}
