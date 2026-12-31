#include "types.h"
#include "ov12_n.h"
#include "ov12_q.h"

typedef struct {
    u16 flags;
    u8 pad2[0xC];
    s16 h7;
    s16 h8;
    u8 pad12[0x1C];
    u8 b2e;
    u8 pad2f[3];
    u8 arr[8];
} Ov12Q;
extern Ov12Q *sub_0204fbdc(s32);
extern void sub_0203dbac(s16, s32, s32);
extern s32 sub_0203bfac(s16);
extern void sub_02051724(s32, s32, s16, s8, s32, s32, u16, u16, u16);
extern u32 sub_0202E4F8(s32, s16, s16, u16, s32, s32, s32, s16);
extern u32 sub_0202e4a0(s32, s16, s16, u16, s32, s32, s32, s16);

void func_ov12_022AB354(s32 a, s32 b, u8 *p) {
    Ov12Q *q;
    s32 i;
    s32 off;
    s32 sum;
    s32 y;
    s32 off2;
    s32 i2;
    q = sub_0204fbdc(a);
    sub_0204fbdc(b);
    sub_0203dbac(0, *(s32 *)(p + 0x78), 6);
    sub_0203dbac(1, *(s32 *)(p + 0x7C), 6);
    sub_0203dbac(2, *(s32 *)(p + 0x80), 6);
    sub_0203dbac(3, *(s32 *)(p + 0x84), 6);
    sub_0203dbac(4, *(s32 *)(p + 0x88), 6);
    sub_0203dbac(5, *(s32 *)(p + 0x8C), 6);
    sub_0203dbac(6, *(s32 *)(p + 0x90), 6);
    sub_0203dbac(7, *(s32 *)(p + 0x94), 6);
    sub_02051724(a, 3, 1, 0xD, 0x10, sub_0203bfac(7), 0, 2, 0x88);
    if ((q->flags & 1) != 0) {
        q->b2e = sub_0202E4F8(0x1FA, q->h7 * 8 + 0x90, q->h8 * 8 + 0x10, 6, 0, 0x80, 2, 0);
        i = 0;
        off = 0;
        do {
            y = q->h8 * 8 + 0x18;
            q->arr[i] = sub_0202E4F8(0x1D3, q->h7 + 0x10, y + off, 7, 0, 0, 0, i);
            i++;
            off += 0x10;
        } while (i < 8);
    } else {
        q->b2e = sub_0202e4a0(0x1FA, q->h7 * 8 + 0x90, q->h8 * 8 + 0x10, 6, 0, 0x80, 2, 0);
        i2 = 0;
        off2 = 0;
        do {
            y = q->h8 * 8 + 0x18;
            q->arr[i2] = sub_0202e4a0(0x1D3, q->h7 + 0x10, y + off2, 7, 0, 0, 0, i2);
            i2++;
            off2 += 0x10;
        } while (i2 < 8);
    }
    sum = 0;
    i = 0;
    do {
        sum += ((s32 *)(p + 0x78))[i];
        i++;
    } while (i < 9);
    sub_0203dbac(0, sum, 6);
    sub_02051724(b, 3, 3, 9, 2, sub_0203bfac(8), 0, 2, 0x88);
    sub_0203dbac(0, *(s32 *)(p + 0x9C), 6);
    sub_02051724(b, 3, 9, 9, 2, sub_0203bfac(8), 0x12, 2, 0x88);
    sub_0203dbac(0, *(s16 *)(p + 0x52), 2);
    sub_02051724(b, 3, 0xF, 9, 2, sub_0203bfac(9), 0x24, 2, 0x88);
}
