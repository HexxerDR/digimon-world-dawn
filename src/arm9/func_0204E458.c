#include "types.h"

extern u8 *sub_02082320(char *, s32);
extern s32 sub_020824b8(u8 *);
extern void sub_0204f8ac(void);
extern void sub_02007528(void *, u8, s32);
extern void sub_0204e528(void);
typedef struct { u16 a; u8 pad[0x2a]; } A2C;
typedef struct { u16 a; u8 pad[0x46]; } A48;
typedef struct {
    u8 a0;
    u8 a1;
    u8 a2;
    u8 a3;
    u16 h4;
    u16 h6;
    s32 w8;
    s32 wc;
    s32 w10;
    s32 w14;
} A21699E8; /* 0x18 */
extern A21699E8 g_arm9_021699E8;
extern u8 g_arm9_02169A00[0x18];
extern A2C g_arm9_02169CD8[];
extern A48 g_arm9_02169A98[];
extern u16 g_arm9_0213E2A0;
extern s32 g_arm9_0213E2A4;

void func_arm9_0204E458(u8 a, u8 b)
{
    s32 i;
    u8 *p;
    u8 *q;

    g_arm9_021699E8.wc = sub_020824b8(sub_02082320((char *)sub_0204e528, 0x120));
    g_arm9_021699E8.a2 = a;
    g_arm9_021699E8.a0 = b;
    g_arm9_021699E8.a1 = a;
    g_arm9_021699E8.a3 = b;
    for (i = 0; i < 0x18; i++) {
        g_arm9_02169CD8[i].a = 0;
    }
    for (i = 0; i < 8; i++) {
        g_arm9_02169A98[i].a = 0;
    }
    sub_0204f8ac();
    g_arm9_0213E2A0 = 0xffff;
    g_arm9_0213E2A4 = 0;
    g_arm9_021699E8.w8 = 0;
    g_arm9_021699E8.w14 = 0;
    g_arm9_021699E8.wc = 0;
    g_arm9_021699E8.w10 = 0;
    g_arm9_021699E8.h4 = 0;
    g_arm9_021699E8.h6 = 0;
    sub_02007528(g_arm9_02169A00, 0, 0x18);
}











