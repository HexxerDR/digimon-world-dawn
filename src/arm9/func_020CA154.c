#include "types.h"
#include "arm9_d.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 w20;
    u8 b24[0x14];
    u8 b38[0x96];
    s16 hce;
} Obj020CA154;

typedef struct {
    u8 pad0[0xc];
    s16 hc;
    u8 padE[10];
} T020CA154;

extern Obj020CA154 *sub_0208245c(void);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020ca41c(u8 *);
extern void sub_020ca918(u8 *, s32);
extern void sub_0204becc(s32);
extern void sub_020cc960(s32, s32, s32);
extern s32 sub_020caeac(u8 *);
extern s32 sub_020ccba0(s32);
extern void sub_020ca5f8(u8 *);
extern void sub_0203db5c(void);
extern u8 *sub_0203de9c(u16);
extern void sub_0203db84(s16, u8 *);
extern void *sub_0203d714(void *, s32);
extern void sub_0202c1ec(void *, s16, s8, s8, u16);
extern s32 sub_0202cbf8(void);
extern s32 sub_0202cbc4(void);
extern u32 sub_02080abc(void);
extern void sub_0204bfa4(s32);
extern void sub_0202cb34(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_0204bf00(void);
extern void sub_020d2f58(void);
extern u32 sub_0204bf88(void);
extern s32 sub_020d2f78(void);
extern void sub_020ca88c(u8 *);
extern void sub_020cb4fc(u8 *);
extern void sub_0202ea00(s32);
extern void sub_020823e8(s32);
extern u8 g_arm9_0211BDB4[];
extern T020CA154 g_arm9_0211BE44[];
extern s32 g_arm9_021F7C20;
extern s32 g_arm9_0212CDCC;

void func_arm9_020CA154(void)
{
    Obj020CA154 *o;
    s32 r;

    o = sub_0208245c();
    switch (o->state) {
    case 0:
        sub_020d2ee8(6, 0, 0);
        sub_020ca41c(o->b24);
        sub_020ca918(o->b38, o->w20);
        sub_0204becc(0x23);
        sub_020cc960(1, 0, 1);
        sub_020cc960(0, 0, 1);
        o->state = 5;
        break;
    case 5:
        sub_020caeac(o->b38);
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) != 1) {
            o->state = 10;
        }
        break;
    case 10:
        r = sub_020caeac(o->b38);
        *(s16 *)(o->b24 + 4) = o->hce;
        sub_020ca5f8(o->b24);
        if (r == 1) {
            o->state = 20;
        }
        break;
    case 20:
        r = 2;
        switch (o->hce) {
        case 0:
            r = 1;
            break;
        case 1:
            r = 1;
            break;
        }
        sub_0203db5c();
        if (o->hce >= 0 && o->hce < 0x15) {
            sub_0203db84(0, sub_0203de9c(o->hce));
        }
        sub_0202c1ec(sub_0203d714(g_arm9_0211BDB4, r), 1, 13, 3, 4);
        o->state = 30;
        break;
    case 30:
        if (sub_0202cbf8() != 0) return;
        r = sub_0202cbc4();
        if (sub_02080abc() & 2) {
            sub_0204bfa4(3);
            r = 1;
        }
        if (r == -1) return;
        sub_0202cb34();
        if (r == 0) {
            o->state = 40;
        } else {
            o->state = 10;
        }
        break;
    case 40:
        sub_020cca80(1, 0, 1);
        sub_020cca80(0, 0, 1);
        o->state = 50;
        break;
    case 50:
        if (sub_020ccba0(1) == 1) return;
        if (sub_020ccba0(0) == 1) return;
        sub_0204bf00();
        sub_020d2f58();
        o->state = 60;
        break;
    case 60:
        if (sub_0204bf88() != -1) return;
        if (sub_020d2f78() != 1) return;
        r = o->hce;
        sub_020ca88c(o->b24);
        sub_020cb4fc(o->b38);
        sub_0202ea00(((T020CA154 *)g_arm9_0211BE44 + r)->hc);
        g_arm9_0212CDCC = r;
        sub_020823e8(g_arm9_021F7C20);
        break;
    }
}
