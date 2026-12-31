#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 b0;
    s8 b1;
    u8 pad2[6];
} Ent02038DB4;

typedef struct {
    s16 x;
    s16 y;
} XY02038DB4;

extern s16 *sub_0204fbdc(u8);
extern void sub_0204fe74(u8, s16, s16, s32, s32, s32);
extern void sub_0207edac(s16 *, s16 *, s32, s32);
extern u16 sub_02060a74(u16, s16, s16, u16);
extern u8 *func_arm9_02062370(s32);
extern void sub_0203d86c(u32, u32, u8 *, s32);
extern void sub_02051724(u8, s32, s32, s32, s32, u8 *, s32, s32, s32);
extern Ent02038DB4 g_arm9_0213AA20[];
extern const XY02038DB4 g_arm9_02101058[16];

/* idx = page of 16 slots */
void func_arm9_02038DB4(u8 a, s32 idx, s16 *out)
{
    s16 v1[2];
    s16 v2[2];
    s16 *q;
    s32 i;
    u8 *e;
    Ent02038DB4 *table = g_arm9_0213AA20; /* loaded before the first call, fn+0x14 */
    s32 no;    /* running slot number (r7) */
    s32 pos;   /* running tile position (r8) */
    s32 first; /* first slot number of the page (sp+0x18) */
    u8 buf[32];

    q = sub_0204fbdc(a);
    sub_0204fe74(a, -1, -1, -1, -1, 0xffff);
    sub_0207edac(v1, v2, 0, 0);
    no = idx * 0x10;
    for (i = 0, pos = 0, first = no; i < 16; i++) {
        if (table[first + i].b1 == 0) {
            out[i] = -1;
        } else {
            out[i] = sub_02060a74(i + 0x256 + first,
                                  v1[1] + q[7] * 8 + g_arm9_02101058[i].x + 0x10,
                                  v2[1] + q[8] * 8 + g_arm9_02101058[i].y + 0x20,
                                  i + 0x10);
            e = func_arm9_02062370(out[i]);
            *(u16 *)(e + 0x86) = 0x41;
            *(u16 *)(e + 0x84) = 1;
        }
        sub_0203d86c(no + 1, 2, buf, 1);
        sub_02051724(a, g_arm9_02101058[i].x / 8, g_arm9_02101058[i].y / 8 + 4, 2, 1, buf, pos, 5, 2);
        no++;
        pos += 2;
    }
}
