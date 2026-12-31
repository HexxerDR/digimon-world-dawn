#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u8 pad4[0x10];
} E020CDEA4;

extern u8 g_arm9_021357C8[];
extern E020CDEA4 g_arm9_021393DC[];
extern s32 func_arm9_020CD978(s32);

s32 func_arm9_020CDEA4(s32 h)
{
    u8 *p;
    s32 i;

    func_arm9_020CD978(h);
    p = g_arm9_021357C8;
    i = 0;
    do {
        if (h == *(s32 *)(p + 0x3c14)) break;
        i++;
        p += 0x14;
    } while (i < 0x32);
    if (i == 0x32) return 0;
    if (i < 0x31) {
        u8 *q = g_arm9_021357C8 + i * 0x14;
        do {
            *(E020CDEA4 *)(q + 0x3c14) = *(E020CDEA4 *)(q + 0x3c28);
            i++;
            q += 0x14;
        } while (i < 0x31);
    }
    g_arm9_021393DC[i].w0 = 0;
    return 1;
}


