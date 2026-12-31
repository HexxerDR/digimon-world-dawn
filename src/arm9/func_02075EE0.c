#include "types.h"

typedef struct {
    u8 pad0[0x1c];
    u16 h1c;
    u8 pad1[0x28 - 0x1e];
    s32 w28;
    s32 w2c;
    u8 pad2[0x34 - 0x30];
    s32 w34;
    u8 pad3[0x58 - 0x38];
    s32 w58;
} P02075EE0;

typedef struct {
    u32 f0;
    u16 h4;
    u8 b6;
} G02134BF0;

extern G02134BF0 g_arm9_02134BF0;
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
extern s32 g_arm9_02181C08[];

void *sub_0208245c(void);
s32 sub_0205a928(void);
void func_arm9_02049ACC(void);
void sub_02049A70(void);
void sub_02007478(s32, void *, s32);
void sub_020770a4(void);
s32 sub_0207a944(u16, s16, s32, u16, u16);
void sub_0207c034(s32, s16, s32);
void sub_02076550(void *);
void sub_0207676C(void *);
void sub_02076B14(void *);
s32 sub_0204cca4(s32, s32, u16, s16, s16);
s32 sub_0204cd00(s32, s32, u16, s16, s16);
s32 sub_0204cd5c(s32, s32, u16, s16, s16);
s32 sub_0204cdb4(s32, s32, u16, s16, s16);
s32 sub_0204cf78(s32);
void sub_02076DB4(void *);
void sub_02076CB0(void *);
void sub_0204BFA4(s32);
void sub_020677E0(void);
void sub_0205A74C(void);
s32 sub_0205A7A4(void);
u32 sub_02080ABC(void);
s32 sub_020801A8(s32, s32, s32, s32);
void func_arm9_02049AB4(void);
void sub_02049A58(void);
void sub_0204D030(s32);
void sub_0204D044(s32);
void func_arm9_0204BF00(void);
void sub_0202B404(s32);
void sub_02077138(void *, s32);
void sub_02075DF8(void *);
void func_arm9_020823D8(u8 *);

void func_arm9_02075EE0(void)
{
    P02075EE0 *p;
    s32 v;

    p = (P02075EE0 *)sub_0208245c();
    v = sub_0205a928();
    p->w58 = v;
    if ((u32)(v + 1) <= 1 && p->h1c == 0x3f3) {
        func_arm9_02049ACC();
        sub_02049A70();
        sub_02007478(0, &g_arm9_02134BF0, 8);
        g_arm9_02134BF0.h4 = 0xffff;
        p->h1c = 0x270f;
    }

    switch (p->h1c) {
    case 0:
        sub_020770a4();
        p->w2c = sub_0207a944(0x16d, 0x10, 0xa8, 0xf, 0);
        sub_0207c034(p->w2c, 1, -1);
        p->w34 = sub_0207a944(0x188, 0xa4, 0xb0, 0xe, 0);
        sub_02076550(p);
        sub_0207676C(p);
        sub_02076B14(p);
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xa00, 0x7fd, 0, 0, 4);
        p->h1c++;
        break;
    case 1:
        if (sub_0204cf78(-1) != 1) {
            p->h1c++;
        }
        break;
    case 2:
        sub_02076DB4(p);
        sub_02076CB0(p);
        p->h1c = 0xa;
        break;
    case 0xa:
        break;
    case 0x3f2:
        sub_0204BFA4(1);
        sub_020677E0();
        sub_0205A74C();
        g_arm9_02134BF0.f0 = g_arm9_021357C8.w24c;
        g_arm9_02134BF0.h4 = g_arm9_021357C8.map;
        g_arm9_02134BF0.b6 = g_arm9_021357C8.b3a28;
        p->h1c++;
        break;
    case 0x3f3:
        if (sub_0205A7A4() != 0) {
            p->h1c++;
        }
        break;
    case 0x3f4:
        sub_0207676C(p);
        sub_02076B14(p);
        sub_0204BFA4(0x8a);
        sub_02077138(p, 2);
        p->h1c++;
        break;
    case 0x3f5:
        if (sub_02080ABC() & 1) {
            sub_020677E0();
            p->h1c = 0x2332;
            return;
        }
        if (!(sub_02080ABC() & 2)) {
            if (sub_020801A8(0, 0xa8, 0x38, 0x10) == 0) {
                return;
            }
        }
        p->h1c = 0x2332;
        return;
    case 0x2332:
        sub_0204BFA4(3);
        p->h1c = 0x384;
        break;
    case 0x270f:
        if (p->w58 == 0) {
            func_arm9_02049AB4();
            sub_02049A58();
            sub_02077138(p, 3);
            p->h1c++;
        } else if (p->w58 == -1) {
            func_arm9_02049ACC();
            sub_02049A70();
            sub_02077138(p, 5);
            p->h1c = 0x2719;
        }
        break;
    case 0x2710:
        if (sub_02080ABC() & 1) {
            sub_020677E0();
            p->h1c = 0x2332;
            return;
        }
        if (!(sub_02080ABC() & 2)) {
            if (sub_020801A8(0, 0xa8, 0x38, 0x10) == 0) {
                return;
            }
        }
        p->h1c = 0x2332;
        return;
    case 0x2719:
        sub_0204D030(-1);
        sub_0204D044(-1);
        func_arm9_0204BF00();
        func_arm9_02049ACC();
        sub_02049A70();
        p->h1c = 0x271a;
        break;
    case 0x271a:
        break;
    case 0x384:
        if (p->w28 != -1) {
            sub_0202B404(p->w28);
            p->w28 = -1;
        }
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xa00, 0x7fd, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xa00, 0x7fd, 0, 0, 4);
        p->h1c++;
        break;
    case 0x385:
        if (sub_0204cf78(-1) != 1) {
            p->h1c++;
        }
        break;
    case 0x386:
        sub_02075DF8(p);
        p->h1c++;
        break;
    case 0x387:
        func_arm9_020823D8((u8 *)p);
        g_arm9_02181C08[2] = 0;
        break;
    default:
        break;
    }
}
