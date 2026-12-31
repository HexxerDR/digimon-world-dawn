#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad4[0xc];
    s32 w10;
    u8 pad14[8];
    u8 *w1c;
} S_020CFF64;

extern u8 g_arm9_021F7F84[] __attribute__((aligned(4)));
extern u8 g_arm9_020CFFFC[];
extern u8 g_arm9_020CFFC8[];

void func_arm9_020CFF64(S_020CFF64 *p)
{
    s32 i;
    p->w1c = g_arm9_021F7F84;
    for (i = 0; i < 8; i++) {
        sub_02007528(p->w1c + i * 0x38, 0, 0x38);
    }
    p->w10 = (s32)g_arm9_020CFFFC;
    p->w0 = (s32)g_arm9_020CFFC8;
}
