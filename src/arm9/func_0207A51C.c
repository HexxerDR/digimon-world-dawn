#include "types.h"
#include "arm9_d.h"

typedef struct {
    s16 h0;
    u8 pad2[0x42];
    u16 h44[8];
    u16 h54[8];
    u8 pad64[0x10];
    u8 b74[8];
    u8 pad7c[0x10];
} A0207A51C;

typedef struct {
    s16 h0;
    u8 pad2[0x1a];
} B0207A51C;

typedef struct {
    s16 h0;
    u8 pad2[0xe];
} C0207A51C;

typedef struct {
    u8 pad0[0x10];
    s32 w10;
} R0207A51C;

extern R0207A51C *sub_02082320(void *, s32);
extern u8 data_0207C4E4[];
extern u8 data_0207CB90[];
extern u32 g_arm9_02187770[];
extern u32 g_arm9_02184A68[];
extern u32 g_arm9_02182768[];
extern u32 g_arm9_02182068[];
extern u32 data_02181C68[];

void func_arm9_0207A51C(void)
{
    s32 i;
    s32 j;
    A0207A51C *a;
    B0207A51C *b;

    sub_02082320(data_0207C4E4, 0x402)->w10 = 0;
    sub_02082320(data_0207CB90, 0x402)->w10 = 0;
    __clear(g_arm9_02187770, 0x2d08);
    __clear(g_arm9_02184A68, 0x2d08);
    __clear(g_arm9_02182768, 0x2300);
    __clear(g_arm9_02182068, 0x700);
    __clear(data_02181C68, 0x400);
    a = (A0207A51C *)g_arm9_02182768;
    b = (B0207A51C *)g_arm9_02182068;
    for (i = 0; i < 0x40; i++) {
        a->h0 = -1;
        b->h0 = -1;
        ((C0207A51C *)data_02181C68)[i].h0 = -1;
        for (j = 0; j < 8; j++) {
            a->b74[j] = 0xff;
            a->h44[j] = 0xffff;
            a->h54[j] = 0xffff;
        }
        a++;
        b++;
    }
}
