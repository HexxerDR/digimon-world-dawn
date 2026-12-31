#include "types.h"
#include "ov00_t.h"

extern s32 func_ov00_021FA95C(s32);
extern s32 func_0202EAFC(s16);
extern s32 sub_021fbe2c(s32, s32 *);
extern s32 Rand(s32);

s32 func_ov00_021FBD64(s16 *out, s32 *vals, s32 kind, s32 unused)
{
    s32 buf[21];
    s32 n;
    s32 i;
    s32 j;
    for (j = 0; j < 0x15; j++) {
        out[j] = -1;
        vals[j] = 0;
    }
    i = n = 0;
    while (i < 0x60 && n < 0x14) {
        s8 *e = (s8 *)func_ov00_021FA95C(i);
        if (e[5] == kind) {
            if (func_0202EAFC(*(s16 *)(e + 0x30)) != 0) {
                out[n] = i;
                vals[n] = 0;
                n++;
            } else {
                s32 c = sub_021fbe2c(i, buf);
                if (c != 0) {
                    out[n] = i;
                    vals[n] = buf[Rand(c)];
                    n++;
                }
            }
        }
        i++;
    }
    return n;
}
