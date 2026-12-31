#include "types.h"
#include "arm9_bb.h"

typedef struct {
    u8 pad0[0x1c];
    u32 w1c;
    s32 w20;
    s32 w24;
    s32 w28;
    s32 w2c;
    s32 w30;
    s32 w34;
    u16 h38;
} O020D3680;

typedef struct {
    u32 w0;
    u16 h4;
    u8 b6;
} B020D3680;

extern O020D3680 *sub_0208245c(void);
extern s32 sub_0203df14(u16);
extern void sub_0202c1ec(s32, s16, s8, s8, u16);
extern s32 sub_0202cbc4(void);
extern s32 sub_0202cbf8(void);
extern u32 sub_02080abc(void);
extern void sub_0202cb34(void);
extern s32 sub_0205a928(void);
extern void sub_0205a74c(void);
extern s32 sub_0205a7a4(void);
extern void sub_0204bfa4(s32);
extern void sub_020823e8(s32);
extern s32 g_arm9_021F814C[];
/* The save data, 0x7B2C bytes. */
typedef struct {
    u8 pad0[0x24c];
    u32 w24c;           /* 0x24c */
    u8 pad250[0x3a28 - 0x250];
    u8 b3a28;           /* 0x3a28 */
    u8 pad3a29[0x5458 - 0x3a29];
    u16 map;            /* 0x5458 */
    u8 pad545a[0x7b2c - 0x545a];
} SaveData;

extern SaveData g_arm9_021357C8;
extern B020D3680 g_arm9_02134BF0;

void func_arm9_020D3680(void)
{
    O020D3680 *o;
    s32 r;
    s32 h;
    u32 fl;
    u16 c;

    o = sub_0208245c();
    switch (o->w2c) {
    case 0:
        fl = o->w1c;
        if (fl & 4) {
            o->w2c = 10;
            return;
        }
        c = 5;
        if (fl & 8) {
            c = 6;
        }
        if ((fl & 0x20) == 0) {
            r = 1;
        } else {
            r = 0;
        }
        h = sub_0203df14(c);
        sub_0202c1ec(h, r, o->w24, o->w20, o->h38 | 0x4000);
        o->w2c = 1;
        return;
    case 1:
        r = sub_0202cbc4();
        if (sub_0202cbf8() == 0) {
            if (sub_02080abc() & 2) {
                r = 1;
            }
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        if (r == 0) {
            o->w2c = 10;
            return;
        }
        o->w30 = 0;
        o->w2c = 0x14;
        return;
    case 10:
        if (o->w1c & 4) {
            o->w2c = 0xb;
            return;
        }
        h = sub_0203df14(7);
        sub_0202c1ec(h, 1, o->w24, o->w20, o->h38 | 0x4002);
        o->w2c = 0xb;
        return;
    case 0xb:
        if (sub_0202cbf8() == 1) {
            return;
        }
        sub_0205a928();
        sub_0205a74c();
        o->w2c = 0xc;
        return;
    case 0xc:
        if (sub_0205a928() != 1) {
            o->w2c = 1000;
            return;
        }
        if (sub_0205a7a4() == 0) {
            return;
        }
        sub_0202cb34();
        if (o->w1c & 4) {
            o->w2c = 0xf;
            return;
        }
        o->w2c = 0xd;
        return;
    case 0xd:
        g_arm9_02134BF0.w0 = g_arm9_021357C8.w24c;
        g_arm9_02134BF0.h4 = g_arm9_021357C8.map;
        g_arm9_02134BF0.b6 = g_arm9_021357C8.b3a28;
        h = sub_0203df14(8);
        sub_0202c1ec(h, 1, o->w24, o->w20, o->h38 | 0x4002);
        sub_0204bfa4(0x8a);
        o->w2c = 0xe;
        return;
    case 0xe:
        if (sub_0202cbf8() == 1) {
            return;
        }
        if ((o->w1c & 0x10) == 0) {
            r = sub_0202cbc4();
        }
        if (o->w28 > 0) {
            if (o->w34 <= 0) {
                r = 0;
            } else {
                o->w34 = o->w34 - 1;
            }
        }
        if (r == -1) {
            return;
        }
        sub_0202cb34();
        o->w2c = 0xf;
        return;
    case 0xf:
        o->w30 = 1;
        o->w2c = 0x14;
        return;
    case 0x14:
        sub_020823e8(g_arm9_021F814C[0]);
        return;
    case 1000:
        o->w30 = 2;
        h = sub_0203df14(9);
        sub_0202c1ec(h, 1, o->w24, o->w20, o->h38 | 0x4002);
        o->w2c = 1001;
        return;
    case 1001:
        g_arm9_021F814C[1] = o->w30;
        break;
    }
}
