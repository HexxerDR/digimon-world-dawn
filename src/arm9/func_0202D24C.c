#include "types.h"
#include "arm9_big_arm9a.h"

typedef struct {
    u8 pad0[0x1c];
    s32 w1c;
    s32 w20;
    u16 h24;
    u8 pad26[2];
    s32 w28;
    u8 pad2c[4];
    s32 w30;
    s32 w34;
    s32 w38;
    u8 pad3c[2];
    u8 b3e;
    s8 b3f;
    u8 pad40;
    u8 b41[3];
    s16 h44;
    s16 h46;
    s16 h48;
    s16 h4a;
    s16 h4c;
    u16 h4e;
} Obj0202D24C;

typedef struct {
    u16 h0;
    u8 pad2[2];
    s32 w4;
    s32 w8;
    u8 b0c;
    u8 pad0d[0x23];
} Rec0202D24C;

typedef struct {
    Rec0202D24C r[3];
} Tab0202D24C;

typedef struct {
    u8 pad0[0xe];
    s16 h0e;
    s16 h10;
    s16 h12;
    s16 h14;
} Ent0202D24C;

extern void *sub_0208245c(void);
extern void sub_0204e848(s32, s32);
extern void sub_0204e82c(s32, s32);
extern s8 sub_0204ed50(s32, s32, s32);
extern s16 sub_0204ece4(s32, s32, s32);
extern void sub_0204ef08(s32, s32, s32);
extern void sub_0204edbc(s32, s32, s32);
extern s32 sub_0204f510(void *);
extern u8 sub_0204d620(s32, s32, s32, s32, s32, s32, s32);
extern u8 sub_0204d5d0(s32, s32, s32, s32, s32, s32, s32);
extern void sub_0202db0c(void *);
extern void sub_0204bfa4(s32);
extern void sub_0202e298(s32, s32);
extern void sub_0202e268(s32, s32);
extern void sub_0202e464(void);
extern void sub_0202e450(void);
extern s32 sub_0202a7c4(s32, s32, void (*)(void));
extern Ent0202D24C *sub_0204fbdc(u8);
extern s32 sub_0202b93c(s32, s32, s32, s32, s32, s32);
extern void sub_0205014c(u16, s32, s32, u16, s32, s32, s32, s32, u8, s8);
extern void sub_0202b404(s32);
extern void sub_0204d044(s32);
extern void sub_0204d030(s32);
extern void sub_0204d7f8(s32, s32);
extern void sub_0204d7d4(s32, s32);
extern void sub_020502c4(u8, s8);
extern void sub_020807cc(void);
extern void sub_020c6d28(s32, s32);
extern void sub_0204f99c(s32);
extern void sub_0204f384(s32);
extern void sub_0204f25c(s32);
extern void sub_0204f208(s32);
extern void sub_020823d8(void *);

extern u8 *g_arm9_cb_0218A86C;
extern s32 g_arm9_0218EA0C[];
extern u32 g_02134A40[];
extern s32 g_arm9_021699F0;
extern const Tab0202D24C data_02100A78;
extern void sub_0202dc5c(void);

void func_arm9_0202D24C(void)
{
    Tab0202D24C tab = data_02100A78;
    Rec0202D24C rec0;
    Rec0202D24C rec1;
    Rec0202D24C rec2;
    Obj0202D24C *obj;
    Ent0202D24C *e;
    u8 *p;
    s32 i;
    s32 q;
    s32 bit;
    s32 x;
    s32 y;

    obj = (Obj0202D24C *)sub_0208245c();
    if (obj->w20 != 0) {
        obj->w20--;
        return;
    }

    switch (obj->w1c) {
    case 0:
        p = g_arm9_cb_0218A86C;
        if (p != 0 && ((*(s16 *)(p + 0xa)) | (*(s16 *)(p + 0x16)) | (*(s16 *)(p + 0x22))) != 0) {
            obj->h24 |= 0x100;
            obj->h44 = 0x65;
        } else {
            obj->h44 = 0;
        }
        obj->b41[0] = 0xff;
        obj->b41[1] = 0xff;
        obj->b41[2] = 0xff;
        obj->b3e = 0xff;
        obj->h46 = (obj->h24 & 2) ? 1 : 0;
        obj->h48 = -1;

        if (obj->h24 & 4) {
            bit = 1;
            sub_0204e848(0, 1);
            obj->b3f = sub_0204ed50(0x10e, -1, obj->h4a);
            sub_0204ef08(1, -1, obj->h4c);
            sub_0204ef08(2, -1, obj->h4c);
        } else {
            bit = 0;
            sub_0204e82c(0, 1);
            obj->b3f = sub_0204ece4(0x10e, -1, obj->h4a);
            sub_0204edbc(1, -1, obj->h4c);
            sub_0204edbc(2, -1, obj->h4c);
        }

        if (!(obj->h24 & 0x10)) {
            rec0 = tab.r[0];
            rec0.h0 |= bit;
            rec0.b0c = obj->b3f;
            if (obj->h24 & 8) {
                rec0.w4 = 2;
                rec0.w8 = 8;
            }
            obj->b41[0] = sub_0204f510(&rec0);
        }

        if (!(obj->h24 & 8)) {
            if (obj->h46 == 0) {
                rec1 = tab.r[1];
                rec2 = tab.r[2];
            } else {
                rec1 = tab.r[2];
                rec2 = tab.r[1];
            }
            if (obj->h24 & 0x10) {
                rec1.w4 = 3;
                rec1.w8 = 5;
                rec2.w4 = 3;
                rec2.w8 = 0xc;
            } else {
                rec1.w4 = 3;
                rec1.w8 = 0xa;
                rec2.w4 = 3;
                rec2.w8 = 0x10;
            }
            rec1.h0 |= bit;
            rec1.b0c = obj->b3f;
            obj->b41[1] = sub_0204f510(&rec1);
            rec2.h0 |= bit;
            rec2.b0c = obj->b3f;
            obj->b41[2] = sub_0204f510(&rec2);

            if (obj->h24 & 4) {
                obj->b3e = sub_0204d620((obj->h4a << 4) + 0xb, 1, 0x7fff, 0x64, 0, 2, 0x2710);
            } else {
                obj->b3e = sub_0204d5d0((obj->h4a << 4) + 0xb, 1, 0x7fff, 0x64, 0, 2, 0x2710);
            }
        }

        sub_0202db0c(obj);
        if (!(obj->h24 & 0x20)) {
            if (obj->h24 & 0x200) {
                sub_0204bfa4(4);
            } else {
                sub_0204bfa4(0x2a);
            }
        }
        obj->w1c++;
        break;

    case 1:
        if (!(obj->h24 & 0x100)) {
            obj->h44 += 0xf;
            if (obj->h24 & 4) {
                sub_0202e298(1, obj->h44);
            } else {
                sub_0202e268(1, obj->h44);
            }
        }
        if (obj->h44 > 0x64) {
            if (!(obj->h24 & 0x100)) {
                if (obj->h24 & 4) {
                    sub_0202e464();
                } else {
                    sub_0202e450();
                }
            }
            obj->w1c++;
        }
        break;

    case 2:
        obj->w28 = sub_0202a7c4(1, obj->h46, sub_0202dc5c);
        if (obj->h24 & 8) {
            e = sub_0204fbdc(obj->b41[0]);
            sub_0202b93c(e->h0e << 3, e->h10 << 3, e->h12 << 3, e->h14 << 3, 0, obj->w28);
            x = (e->h0e + e->h12) << 3;
            y = (e->h10 + e->h14) << 3;
            sub_0205014c(0x15a, x - 0x10, y - 0x10, obj->h4e, 0, 0, 0, 0, obj->b41[0], 0);
        } else {
            e = sub_0204fbdc(obj->b41[1]);
            sub_0202b93c(e->h0e << 3, e->h10 << 3, e->h12 << 3, e->h14 << 3, 0, obj->w28);
            e = sub_0204fbdc(obj->b41[2]);
            sub_0202b93c(e->h0e << 3, e->h10 << 3, e->h12 << 3, e->h14 << 3, 0, obj->w28);
        }
        obj->w1c = 0x1f4;
        break;

    case 0x1f4:
        if (obj->h48 != -1) {
            sub_0202b404(obj->w28);
            if (obj->b3e != 0xff) {
                if (obj->h24 & 4) {
                    sub_0204d044(obj->b3e);
                    sub_0204d7f8((obj->h4a << 4) + 0xb, 1);
                    obj->b3e = sub_0204d620((obj->h4a << 4) + 0xb, 1, 0x5bff, 0x46, 0, 8, 0x2710);
                } else {
                    sub_0204d030(obj->b3e);
                    sub_0204d7d4((obj->h4a << 4) + 0xb, 1);
                    obj->b3e = sub_0204d5d0((obj->h4a << 4) + 0xb, 1, 0x5bff, 0x46, 0, 8, 0x2710);
                }
            }
            sub_020502c4(obj->b41[0], 0);
            obj->w20 = 0x1e;
            obj->w1c = 0x2710;
        }
        break;

    case 0x2710:
        if (obj->h24 & 0x100) {
            obj->w1c = 0x2712;
        } else {
            obj->h44 = 0x64;
            obj->w1c = 0x2711;
        }
        break;

    case 0x2711:
        obj->h44 -= 0xa;
        if (obj->h24 & 4) {
            sub_0202e298(1, obj->h44);
        } else {
            sub_0202e268(1, obj->h44);
        }
        if (obj->h44 < 0) {
            obj->w1c++;
        }
        break;

    case 0x2712:
        q = obj->w30;
        if (q != 0) {
            if (q != 0) {
                sub_020807cc();
            }
            sub_020c6d28(g_arm9_0218EA0C[0], q);
        }
        q = obj->w34;
        if (q != 0) {
            if (q != 0) {
                sub_020807cc();
            }
            sub_020c6d28(g_arm9_0218EA0C[0], q);
        }
        q = obj->w38;
        if (q != 0) {
            if (q != 0) {
                sub_020807cc();
            }
            sub_020c6d28(g_arm9_0218EA0C[0], q);
        }
        for (i = 0; i < 3; i++) {
            if (obj->b41[i] != 0xff) {
                sub_0204f99c(obj->b41[i]);
            }
        }
        if (obj->h24 & 4) {
            if (obj->b3e != 0xff) {
                sub_0204d044(obj->b3e);
            }
            sub_0204f384(obj->b3f);
            sub_0204f25c(1);
            sub_0204f25c(2);
        } else {
            if (obj->b3e != 0xff) {
                sub_0204d030(obj->b3e);
            }
            sub_0204f384(obj->b3f);
            sub_0204f208(1);
            sub_0204f208(2);
        }
        if (!(obj->h24 & 0x100)) {
            if (obj->h24 & 4) {
                sub_0202e464();
            } else {
                sub_0202e450();
            }
        }
        obj->w1c++;
        break;

    case 0x2713:
        *(s16 *)g_02134A40 = obj->h48;
        sub_020823d8(obj);
        g_arm9_021699F0 = 0;
        break;
    }
}
