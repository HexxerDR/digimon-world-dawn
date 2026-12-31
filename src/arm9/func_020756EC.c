#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s16 h0;
    s16 h2;
    s16 h4;
    s16 h6;
} S020756EC;

typedef struct {
    s32 w0;
    s32 w4;
    s32 w8;
    s32 wc;
    s32 w10;
    s16 h14;
    s16 h16;
} B020756EC;

extern S020756EC g_arm9_02181208[];
extern S020756EC g_arm9_02181408[];
extern void sub_02049f5c_r(B020756EC *);

void func_arm9_020756EC(void)
{
    s32 i;
    s32 j;
    j = 0;
    i = j;
    for (; i < 0x20; i++) {
        s16 t0 = g_arm9_02181208[i].h0;
        s16 t1 = g_arm9_02181208[i].h2;
        s16 t2 = g_arm9_02181208[i].h4;
        s16 t3 = g_arm9_02181208[i].h6;
        g_arm9_02181408[j].h6 = t0;
        g_arm9_02181408[j + 1].h6 = t1;
        g_arm9_02181408[j + 2].h6 = t2;
        g_arm9_02181408[j + 3].h6 = t3;
        j += 4;
    }
    {
        B020756EC b = {0};
        b.w4 = (s32)g_arm9_02181408;
        b.w8 = 0x7000400;
        b.h14 = 0x400;
        sub_02049f5c_r(&b);
    }
}



