#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    u16 h4;
} E020D2DD8;

extern u8 g_arm9_021393DC[];
extern E020D2DD8 *sub_020cdda0_r(u8 *, s32);
extern s32 sub_020ce9c4(u16);

s32 func_arm9_020D2DD8(s32 *o, s32 *out)
{
    s32 n;
    s32 i;
    s32 k;
    s32 j;
    s32 v;

    for (i = 0; i < 8; i++) {
        out[i] = 0x30;
    }
    n = 0;
    k = n;
    for (i = 0; i < 8; i++) {
        if (o[0xc + i] != 0) {
            v = sub_020ce9c4(sub_020cdda0_r(g_arm9_021393DC, o[0xc + i])->h4);
            if (v != 0x2f) {
                j = 0;
                if (n > 0) {
                    do {
                        if (v == out[j]) {
                            break;
                        }
                        j++;
                    } while (j < n);
                }
                if (j == n) {
                    out[n] = v;
                    n++;
                }
            }
        }
    }
    return n;
}

