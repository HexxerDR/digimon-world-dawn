#include "types.h"

extern u8 *sub_0208245c(void);
extern void sub_020d2ee8(s32, s32, s32);
extern void sub_020cc960(s32, s32, s32);
extern void sub_0204becc(s32);
extern s32 sub_020dca74(u8 *);
extern u32 sub_02080aac(void);
extern s32 sub_0203df14(s32);
extern void sub_0202c1ec(s32, s32, s32, s32, s32);
extern s32 sub_0202cbc4(void);
extern void sub_0202cb34(void);
extern void sub_020cca80(s32, s32, s32);
extern void sub_02058898(s32, s32, s32, u16 *);
extern void sub_02058854(void);
extern void sub_020588d4(s32, s32);
extern void sub_020586dc(void);
extern s32 sub_02058700(void);
extern long long sub_020d3b40(u16 *);
extern s32 sub_020dcac8(u8 *, long long);
extern void sub_0204bfa4(s32);
extern void sub_020df874(u16 *, u16 *, s32);
extern void sub_020dcd58(u8 *, long long, void *);
extern s32 sub_0202cbf8(void);
extern u32 sub_02080abc(void);
extern s32 sub_020dc960(u8 *);
extern void sub_020dc9b0(u8 *);
extern void sub_020d3598(s32, s32, s32, s32);
extern s32 sub_020d3618(void);
extern s32 sub_020ccba0(s32);
extern void func_arm9_0204BF00(void);
extern void sub_020d2f58(void);
extern s32 sub_020d2f78(void);
extern s32 sub_0204bf88(void);
extern void sub_020823e8(s32);
extern u8 g_arm9_021357E8[];
extern s32 g_arm9_021F8158[];

typedef struct {
    u8 pad[0x1c];
    s32 state;
    u8 pad20[4];
    u16 f24[13];
    u16 f3e[7];
    long long f4c;
    u16 f54;
    u8 pad56[2];
    s32 f58;
} Obj;

typedef struct {
    u8 kind;
    u8 count;
    u16 data[7];
} Msg;

void func_arm9_020D3D34(void)
{
    Obj *o = (Obj *)sub_0208245c();
    Msg msg;
    s32 r;
    s32 i;

    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        sub_0204becc(0x1c);
        o->state = (sub_020dca74(g_arm9_021357E8) == 0x10) ? 0x64 : 0xc8;
        if (sub_02080aac() & 0x2000) {
            o->state = 0x64;
        }
        return;
    case 0x64:
        sub_0202c1ec(sub_0203df14(0xf), 1, 6, 5, 0x4002);
        o->state = 0x65;
        return;
    case 0x65:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x258;
        return;
    case 0xc8:
        sub_02058898(4, 1, 0xc, o->f24);
        sub_02058854();
        sub_020588d4(2, 0);
        sub_020586dc();
        o->state = 0xc9;
        return;
    case 0xc9:
        if (sub_02058700() == 0) {
            return;
        }
        if (o->f24[0] == 0xffff) {
            o->state = 0x1f4;
            return;
        }
        o->f4c = sub_020d3b40(o->f24);
        switch (sub_020dcac8(g_arm9_021357E8, o->f4c)) {
        case 0:
            o->state = 0x190;
            return;
        case -2:
            o->f54 = 0xb;
            o->state = 0x12c;
            return;
        case -1:
            o->f54 = 0xc;
            o->state = 0x12c;
            return;
        case -4:
        case -3:
            o->f54 = 0xb;
            o->state = 0x12c;
            return;
        case -5:
            o->f54 = 0xa;
            o->state = 0x12c;
            return;
        }
        break;
    case 0x12c:
        sub_0202c1ec(sub_0203df14(o->f54), 1, 6, 5, 2);
        sub_0204bfa4(4);
        o->state = 0x12d;
        return;
    case 0x12d:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x1f4;
        return;
    case 0x190:
        sub_0202c1ec(sub_0203df14(0xd), 1, 6, 5, 2);
        o->state = 0x191;
        return;
    case 0x191:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        sub_02058898(2, 1, 5, o->f3e);
        sub_02058854();
        sub_020588d4(2, 0);
        sub_020586dc();
        o->state = 0x192;
        return;
    case 0x192:
        if (sub_02058700() == 0) {
            return;
        }
        msg.kind = 0x12;
        msg.count = 0;
        for (i = 0; i < 7; i++) {
            if (o->f3e[i] == 0xffff) {
                break;
            }
            msg.count++;
        }
        sub_020df874(o->f3e, msg.data, msg.count);
        sub_020dcd58(g_arm9_021357E8, o->f4c, &msg);
        sub_0202c1ec(sub_0203df14(0xe), 1, 6, 5, 2);
        o->state = 0x193;
        return;
    case 0x193:
        if (sub_0202cbc4() == -1) {
            return;
        }
        sub_0202cb34();
        o->state = 0x258;
        return;
    case 0x1f4:
        sub_0202c1ec(sub_0203df14(0x10), 1, 6, 5, 0);
        o->state = 0x1f5;
        return;
    case 0x1f5:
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
            o->state = 0x258;
            return;
        }
        o->state = 0xc8;
        return;
    case 0x258:
        if (sub_020dc960(g_arm9_021357E8) == 0) {
            o->state = 0x25a;
            return;
        }
        sub_020dc9b0(g_arm9_021357E8);
        sub_020d3598(1, 5, 6, 0);
        o->state = 0x259;
        return;
    case 0x259:
        o->f58 = sub_020d3618();
        if (o->f58 != -1) {
            o->state = 0x25a;
        }
        return;
    case 0x25a:
        sub_020cca80(1, 0, 4);
        sub_020cca80(0, 0, 4);
        o->state = 0x25b;
        return;
    case 0x25b:
        if (sub_020ccba0(0) == 1) {
            return;
        }
        if (sub_020ccba0(1) == 1) {
            return;
        }
        func_arm9_0204BF00();
        sub_020d2f58();
        o->state = 0x25c;
        return;
    case 0x25c:
        if (sub_020d2f78() == 0) {
            return;
        }
        if (sub_0204bf88() != -1) {
            return;
        }
        sub_020823e8(g_arm9_021F8158[0]);
        return;
    }
}
