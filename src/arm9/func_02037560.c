#include "types.h"

typedef struct { s16 a; s16 b; } P37560;
typedef struct { u8 pad[1]; s8 f; u8 pad2[4]; s16 v; } E37560;

extern E37560 g_arm9_0213AA20[];

void func_arm9_02037560(s8 *out)
{
    P37560 buf[64];
    P37560 *bp;
    s32 i;
    E37560 *t;
    s32 i2;
    s32 j;
    s32 k;

    t = g_arm9_0213AA20;
    bp = buf;
    for (i = 0; i < 64; i++) {
        buf[i].a = i;
        if (t[i].f != 0) {
            buf[i].b = t[i].v;
        } else {
            buf[i].b = 0;
        }
    }
    for (i2 = 0; i2 < 0x3e; i2++) {
        for (j = 0x3f; j > i2; j--) {
            if (buf[j].b > buf[j - 1].b) {
                s16 t = buf[j - 1].a;
                buf[j - 1].a = buf[j].a;
                buf[j].a = t;
                t = buf[j - 1].b;
                buf[j - 1].b = buf[j].b;
                buf[j].b = t;
            }
        }
    }
    for (k = 0; k < 10; k++) {
        if (buf[k].b != 0) {
            out[k] = buf[k].a;
        } else {
            out[k] = -1;
        }
    }
}
