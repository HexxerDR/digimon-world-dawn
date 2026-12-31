#include "types.h"

extern s8 *data_02253A40;
extern s8 data_0224FBDC[];

void sub_02232548(void);
void sub_02244d90(s32);

void func_ov03_02232474(s32 a0)
{
    s8 ip;
    s8 *g;
    s8 nw;
    s8 cur;
    s8 old64;
    s8 *tab;

    g = data_02253A40;
    ip = g[0x63];
    tab = data_0224FBDC + ip * 4;
    nw = tab[a0];
    g[0x63] = nw;
    g = data_02253A40;
    cur = g[0x63];
    if (cur == 0xd && (a0 == 1 || a0 == 3)) {
        g[0x64] = ip;
    } else if (cur == -1) {
        old64 = g[0x64];
        if (old64 == 1 || old64 == 0xa) {
            g[0x63] = 0xa;
        } else {
            g[0x63] = 0xb;
        }
    } else if (cur == -2) {
        old64 = g[0x64];
        if (old64 == 1 || old64 == 0xa) {
            g[0x63] = 1;
        } else {
            g[0x63] = 2;
        }
    }
    sub_02232548();
    sub_02244d90(8);
}
