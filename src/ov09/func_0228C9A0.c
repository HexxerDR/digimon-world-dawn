#include "types.h"

typedef struct {
    u16 v[10];
} Tbl10;

typedef struct {
    u8 b[4];
} Bytes4;

typedef struct {
    u8 b[12];
} Bytes12;

typedef struct {
    s16 x;
    s16 y;
    Bytes4 ids;
} Pos8;

typedef struct WindowParam0228C9A0 {
    u16 unk0;           /* 0x00 */
    s32 x;              /* 0x04 */
    s32 y;              /* 0x08 */
    s8 font;            /* 0x0C */
    s32 w;              /* 0x10 */
    s32 h;              /* 0x14 */
    s32 unk18;          /* 0x18 */
    s32 unk1C;          /* 0x1C */
    u16 unk20;          /* 0x20 */
    u16 unk22;          /* 0x22 */
    u16 unk24;          /* 0x24 */
    u16 tile;           /* 0x26 */
    u16 unk28;          /* 0x28 */
    s32 unk2C;          /* 0x2C */
} WindowParam0228C9A0;

extern Tbl10 g_0228F0C0;
extern u8 g_02291380[];
extern u8 g_0228F19C[] __attribute__((aligned(4)));
extern u8 g_0228F9E0[];

Bytes4 *sub_020cea84(long);
void sub_02061c88(void);
void sub_0207ad14(long);
u8 sub_0204e95c(long, long, s8);
u8 sub_0204f510(WindowParam0228C9A0 *);
void sub_020603f0(void);
long sub_020ce9c4(long);
long sub_020ceb60(long);
long sub_0207aaa8(long, s16, s16, long, u16);
void sub_0207d298(long, long);
void sub_0207c2bc(long, long);
void sub_020ceab4(long, Pos8 *);
long sub_02060a74(u16, s16, s16, u16);
u8 *sub_02062370(u16);
void sub_0204fe74(u8, long, long, long, long, u16);
Bytes12 *sub_020ce9f4(long);
long sub_020ce934(long);
long sub_0203d714(void *, long);
void sub_02051724(u8, long, long, long, long, long, long, long, long);
long sub_020ce994(long);
long sub_020ce964(long);
void sub_0203d86c(long, long, void *, long);
long sub_020cec20(u16);

void func_ov09_0228C9A0(u8 *p, long a)
{
    WindowParam0228C9A0 param;
    Bytes12 info;
    Tbl10 tbl = g_0228F0C0;
    u16 r1c[10];
    Pos8 pos;
    unsigned long k = 4;
    long zero = 0;
    u16 v;
    u16 r5;
    long t;
    long ret;

    __memcpy(&pos.ids, sub_020cea84(a), sizeof(Bytes4));
    v = *(u16 *)(p + 0x54);
    if (v & 0x10) {
        sub_02061c88();
        sub_0207ad14(*(long *)(g_02291380 + 0x38));
        sub_0207ad14(*(long *)(g_02291380 + 0x44));
    } else {
        *(u16 *)(p + 0x54) = v | 0x10;
        (p + k)[0x56] = sub_0204e95c(0x97, -1, (s8)zero);
        param.unk0 = 1;
        param.x = 0xb;
        param.y = 0;
        param.font = *(s8 *)((p + k) + 0x56);
        param.w = 0x2b;
        param.h = 0;
        param.unk18 = 0x15;
        param.unk1C = 0x13;
        param.unk22 = 0;
        param.unk20 = 0;
        param.unk24 = 0x12c;
        param.tile = 0;
        param.unk28 = 0xffff;
        param.unk2C = 0;
        (p + k)[0x66] = sub_0204f510(&param);
        sub_020603f0();
    }
    if (sub_020ceb60(sub_020ce9c4(a)) != -1) {
        ret = sub_0207aaa8((u16)sub_020ceb60(sub_020ce9c4(a)), 0xe0, 0x9a, 6, 0);
        *(long *)(g_02291380 + 0x44) = ret;
        sub_0207d298(ret, 1);
        sub_0207c2bc(*(long *)(g_02291380 + 0x44), 0x10);
    }
    ret = sub_0207aaa8(0x25b, 0x80, 0x68, 4, 0);
    *(long *)(g_02291380 + 0x38) = ret;
    sub_0207d298(ret, 1);
    sub_0207c2bc(*(long *)(g_02291380 + 0x38), 0x10);

    sub_020ceab4(a, &pos);
    *(u16 *)(g_02291380 + 4) = sub_02060a74(*(u16 *)&pos.ids.b[0], pos.x + 0x78, pos.y + 0x8c, 0);
    *(u16 *)(sub_02062370(*(u16 *)(g_02291380 + 4)) + 0x84) = 0;
    if (*(s16 *)&pos.ids.b[2] != -1) {
        sub_020ceab4(a, &pos);
        *(u16 *)(g_02291380 + 6) = sub_02060a74(*(u16 *)&pos.ids.b[2], pos.x + 0x78, pos.y + 0x8c, 0);
        *(u16 *)(sub_02062370(*(u16 *)(g_02291380 + 6)) + 0x84) = 0;
    }
    sub_0204fe74((p + k)[0x66], -1, -1, -1, -1, 0xffff);

    r5 = 0;
    info = *sub_020ce9f4(a);
    t = sub_0203d714(g_0228F19C, sub_020ce934(a));
    sub_02051724((p + k)[0x66], 7, 2, 0xa, 2, t, r5, 2, 0x80);
    r5 += 0x14;
    t = sub_0203d714(g_0228F9E0, 0x4c);
    sub_02051724((p + k)[0x66], 8, 6, 6, 2, t, r5, 2, 0x80);
    r5 += 0xc;
    t = sub_0203d714(g_0228F9E0, 0x4d);
    sub_02051724((p + k)[0x66], 8, 8, 6, 2, t, r5, 2, 0x80);
    r5 += 0xc;
    t = sub_0203d714(g_0228F9E0, 0x4e);
    sub_02051724((p + k)[0x66], 8, 0xa, 4, 2, t, r5, 2, 0x80);
    r5 += 8;
    t = sub_0203d714(g_0228F9E0, 0x4f);
    sub_02051724((p + k)[0x66], 8, 0xc, 7, 2, t, r5, 2, 0x80);
    r5 += 0xe;
    sub_02051724((p + k)[0x66], 0x11, 6, 2, 2, (long)&tbl.v[sub_020ce994(a) * 2], r5, 2, 0x80);
    r5 += 4;
    sub_0203d86c(sub_020ce964(a), 3, r1c, 0);
    sub_02051724((p + k)[0x66], 0x10, 8, 3, 2, (long)r1c, r5, 2, 0x80);
    r5 += 6;
    t = sub_0203d714(g_0228F9E0, (*(u16 *)&info.b[0] & 0xff) + 0x53);
    sub_02051724((p + k)[0x66], 0xd, 0xa, 6, 2, t, r5, 2, 0x88);
    r5 += 0xc;
    if (*(s16 *)&info.b[10] == -1) {
        switch (sub_020cec20(*(u16 *)&info.b[0])) {
        case 1:
            sub_0203d86c(0x3e7, 4, r1c, 0);
            sub_02051724((p + k)[0x66], 0xf, 0xc, 4, 2, (long)r1c, r5, 2, 0x80);
            break;
        case 2:
            sub_0203d86c(0x578, 4, r1c, 0);
            sub_02051724((p + k)[0x66], 0xf, 0xc, 4, 2, (long)r1c, r5, 2, 0x80);
            break;
        case 0:
        case 3:
        case 4:
        default:
            r1c[0] = r1c[1] = r1c[2] = r1c[3] = 0x18;
            r1c[4] = 0xffff;
            sub_02051724((p + k)[0x66], 0xf, 0xc, 4, 2, (long)r1c, r5, 2, 0x80);
            break;
        }
    } else {
        sub_0203d86c(*(s16 *)&info.b[10], 4, r1c, 0);
        sub_02051724((p + k)[0x66], 0xf, 0xc, 4, 2, (long)r1c, r5, 2, 0x80);
    }
}



