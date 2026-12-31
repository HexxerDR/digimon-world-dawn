#include "types.h"

typedef struct {
    u8 pad0[0x1a];
    u16 h1a;
    u8 pad1c[2];
    s16 h1e;
    u8 pad20[4];
    u16 h24;
    u16 h26;
    u8 pad28[0x30];
} E0207AEC0;

typedef struct {
    s16 h0;
    u8 pad2[0x22];
    u32 *p24[8];
    u8 pad44[0x10];
    u16 h54[8];
    u8 pad64[0x20];
    u8 b84[8];
} S0207AEC0;

extern E0207AEC0 g_arm9_02184A68[];
extern S0207AEC0 *sub_0207b154(s32);
extern s32 sub_0204b90c(u8, s32);

void func_arm9_0207AEC0(u32 lim)
{
    s32 w;
    s32 i;
    S0207AEC0 *s;
    s32 j;
    E0207AEC0 *e;
    u32 h;

    w = 0;
    do {
        s = sub_0207b154((s16)w);
        for (i = 0; i < 8; i++) {
            h = s->h54[i];
            if (h == 0xffff || h < lim) {
                continue;
            }
            s->b84[i] = 1;
            s->h54[i] = sub_0204b90c(4, (s->p24[i][4] >> 7) + 1);
            for (j = 0, e = g_arm9_02184A68; j < 0x83; j++, e++) {
                if (e->h1a & 1) {
                    if (e->h1e == s->h0 && e->h26 == i) {
                        e->h24 = s->h54[i];
                    }
                }
            }
        }
        w++;
    } while (w < 0x40);
}
