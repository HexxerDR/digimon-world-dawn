/* arm9 0x020D3BD0-0x020D43F4, 5 functions: entering a friend code and name, one task.
 * Built from src\arm9\func_<ADDR>.c; functions are in ROM order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_lib_h.h"
#include "shared/globals.h"
#include "shared/heap.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/globals_h.h"
#include "shared/overlays.h"
#include "shared/overlays_h.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"

/* work area of the task 020D3D34 */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state; /* 0x1c */
    u8 unk20[4];
    u16 code[13];  /* 0x24: the letters typed, 0xffff = none */
    u16 name[7];   /* 0x3e */
    unsigned long long number; /* 0x4c */
    u16 message; /* 0x54 */
    u8 unk56[2];
    s32 result; /* 0x58 */
} Work020D3BD0;

void func_arm9_020D3BD0(void);
s32 func_arm9_020D3C18(void);
void func_arm9_020D3C34(Work020D3BD0 *o);
void func_arm9_020D3D08(void);
void func_arm9_020D3D34(void);

/* .bss: id of the task */
u32 g_arm9_021F8158;

/* 0x020D3BD0 */
void func_arm9_020D3BD0(void)
{
    Work020D3BD0 *p = sub_02082320(func_arm9_020D3D34, 0x110);
    p->destroy = func_arm9_020D3D08;
    p->state = 0;
    func_arm9_020D3C34(p);
    g_arm9_021F8158 = sub_020824b8(p);
}

/* 0x020D3C18 */
s32 func_arm9_020D3C18(void)
{
    return g_arm9_021F8158 == 0;
}

/* 0x020D3C34 */
void func_arm9_020D3C34(Work020D3BD0 *o)
{
    s32 i;
    s32 a;
    s32 b;
    s32 j;
    sub_0202de40();
    sub_0202de5c();
    sub_0202eb88(0xb);
    reg_GX_POWCNT = reg_GX_POWCNT | 0x8000;
    i = 0;
    a = i;
    b = i;
    do {
        sub_0204b62c(i, a, a);
        sub_0204b64c(i, b, b);
        i++;
    } while (i < 4);
    sub_0204e82c(0, 1);
    sub_0204e848(0, 1);
    sub_0204ef08(2, -1, 0xf);
    j = 0;
    do {
        o->code[j] = 0xffff;
        j++;
    } while (j < 13);
    j = 0;
    do {
        o->name[j] = 0xffff;
        j++;
    } while (j < 6);
    o->state = 0;
}

/* 0x020D3D08 */
void func_arm9_020D3D08(void)
{
    sub_0208245c();
    sub_0204f25c(2);
    sub_0202de40();
    sub_0202de5c();
    g_arm9_021F8158 = 0;
}

/* 0x020D3D34 */
void func_arm9_020D3D34(void)
{
    Work020D3BD0 *o = sub_0208245c();
    FriendName friendName;
    s32 r;
    s32 i;

    switch (o->state) {
    case 0:
        sub_020d2ee8(0, 0, 0);
        sub_020cc960(1, 0, 4);
        sub_020cc960(0, 0, 4);
        sub_0204becc(0x1c);
        o->state = (sub_020dca74(g_021357C8.unk20) == 0x10) ? 0x64 : 0xc8;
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
        sub_02058898(4, 1, 0xc, o->code);
        sub_02058854();
        sub_020588d4(2, 0);
        sub_020586dc();
        o->state = 0xc9;
        return;
    case 0xc9:
        if (sub_02058700() == 0) {
            return;
        }
        if (o->code[0] == 0xffff) {
            o->state = 0x1f4;
            return;
        }
        o->number = sub_020d3b40(o->code);
        switch (sub_020dcac8(g_021357C8.unk20, o->number)) {
        case 0:
            o->state = 0x190;
            return;
        case -2:
            o->message = 0xb;
            o->state = 0x12c;
            return;
        case -1:
            o->message = 0xc;
            o->state = 0x12c;
            return;
        case -4:
        case -3:
            o->message = 0xb;
            o->state = 0x12c;
            return;
        case -5:
            o->message = 0xa;
            o->state = 0x12c;
            return;
        }
        break;
    case 0x12c:
        sub_0202c1ec(sub_0203df14(o->message), 1, 6, 5, 2);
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
        sub_02058898(2, 1, 5, o->name);
        sub_02058854();
        sub_020588d4(2, 0);
        sub_020586dc();
        o->state = 0x192;
        return;
    case 0x192:
        if (sub_02058700() == 0) {
            return;
        }
        friendName.kind = 0x12;
        friendName.length = 0;
        for (i = 0; i < 7; i++) {
            if (o->name[i] == 0xffff) {
                break;
            }
            friendName.length++;
        }
        sub_020df874(o->name, friendName.text, friendName.length);
        sub_020dcd58(g_021357C8.unk20, o->number, &friendName);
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
        if (sub_020dc960(g_021357C8.unk20) == 0) {
            o->state = 0x25a;
            return;
        }
        sub_020dc9b0(g_021357C8.unk20);
        sub_020d3598(1, 5, 6, 0);
        o->state = 0x259;
        return;
    case 0x259:
        o->result = sub_020d3618();
        if (o->result != -1) {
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
        sub_0204bf00();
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
        sub_020823e8(g_arm9_021F8158);
        return;
    }
}
