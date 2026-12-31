/* arm9_020537dc: 20 functions 0x020537DC-0x020540A4 (merged from src\arm9\func_<ADDR>.c). No compiler flag.
 * The 84 functions behind them are a file of their own, arm9_020540a4: here every variable is loaded by its own
 * address, there every variable is reached from 0x0216C5A8, the start of its .bss (-ipa file). */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/ov00.h"
#include "shared/ov02.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 wait;
} O020537DC;
typedef struct {
    u8 pad0[0x1c];
    s32 state;
    s32 w20;
} Obj02053ABC;

typedef struct {
    s32 id;
    u16 value;
    u16 unk6;
} SlotRec;

/* 0216C0F8 */
typedef struct {
    u8 unk0;
    u8 unk1;
} State0216C0F8;

typedef struct {
    u8 v[4];
} Flags0216C5A4;

/* own function that is used before its definition */
void func_arm9_02054074(void);

/* .bss, in reverse address order */
Flags0216C5A4 tbl_0216C5A4;
DigimonData g_arm9_0216C178[3];
SlotRec g_arm9_0216C160[3];
u32 g_arm9_0216C148[6];
SlotRec g_arm9_0216C130[3];
SlotRec g_arm9_0216C118[3];
u32 data_0216C104[5];
u16 g_arm9_0216C0FA[5];
State0216C0F8 data_0216C0F8;

/* 0x020537DC */
void func_arm9_020537DC(void)
{
    O020537DC *o;
    u8 *q;
    u32 i;
    u32 f;

    o = sub_0208245c();
    if (o->wait > 0) {
        o->wait = o->wait - 1;
        return;
    }
    switch (o->state) {
    case 0:
        if (sub_0204cf44() == 0) {
            sub_0203e534();
            sub_0202a610(0);
            sub_0204bfa4(0x23);
            sub_0202e110(0x7fff, 0, 4);
            sub_0202e1bc(0x7fff, 0, 4);

            o->state = o->state + 1;
        }
        return;
    case 1:
        if (sub_0204cf78(-1) == 1) {
            return;
        }
        if (sub_0204cf8c(-1) == 1) {
            return;
        }
        sub_0204c19c();
        sub_0204c1b4();
        func_022036C8();
        sub_020664ac();
        o->state = o->state + 1;
        return;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        i = 0;
        do {
            g_arm9_0216C148[i] = 0;
            i = (i + 1) & 0xff;
        } while (i < 6);
        data_0216C0F8.unk0 = 0;
        func_arm9_02054074();
        o->state = o->state + 1;
        return;
    case 3:
        sub_0202a610(2);
        o->state = o->state + 1;
    case 4:
        func_ov02_02227E30(0);
        o->state = o->state + 1;
        return;
    case 5:
        if (data_0216C0F8.unk1 != 0) {
            o->state = 10;
        }
        return;
    case 10:
        sub_0202de40();
        sub_0202de5c();
        q = func_ov02_02228C70();
        sub_0203e8ec(0xffff801b, q[0x703d]);
        f = 0;
        if (q[0x703d] == 1 && ((sub_0205487c() & 0x20) == 0 ? 1 : f)) {
            sub_0202ea00(0xc25);
            sub_0202ea00(0xc2c);
            sub_0202ea00(0xc2d);
            sub_0202ea00(0xc21);
            f = 1;
        }
        sub_0202a610(1);
        sub_0202a610(0x13);
        func_ov00_022036F4();
        if (f == 0 && ((sub_0205487c() & 0x80) != 0 ? 1 : 0)) {
            sub_0204c1b4();
        } else {
            if (f == 1) {
                sub_02066d04(3);
                sub_02066d04(2);
                sub_02066d04(1);
            }
            sub_0202e000(0, 0, 4);
            sub_0202e088(0, 0, 4);
            o->wait = 0x20;
        }
        o->state = 1000;
        return;
    case 1000:
        sub_0203e8ec(0xffff8012, 1);
        sub_020823d8(o);
        sub_0203e548();
        func_ov00_022034D0();
        sub_02054914(0);
        return;
    }
}

/* 0x02053ABC */
void func_arm9_02053ABC(void)
{
    Obj02053ABC *o;
    s32 r;
    u8 *q;

    o = sub_0208245c();
    if (o->w20 > 0) {
        o->w20--;
        return;
    }
    switch (o->state) {
    case 0:
        sub_0203e534();
        sub_0202a610(0);
        sub_0202e110(0, 0, 4);
        sub_0202e1bc(0, 0, 4);
        o->w20 = 0x20;
        o->state = o->state + 1;
        break;
    case 1:
        func_022036C8();
        sub_020664ac();
        o->state = o->state + 1;
        break;
    case 2:
        sub_0207ac0c();
        sub_0207ac30();
        sub_02060524();
        func_ov00_021FEE9C();
        func_02200C94();
        o->state = o->state + 1;
        break;
    case 3:
        sub_0202a610(2);
        o->state = o->state + 1;
    case 4:
        func_ov02_0224D8F8();
        o->state = o->state + 1;
        break;
    case 5:
        r = func_ov02_0224D928();
        if (r == 1) {
            sub_0202deac();
            sub_0202df54();
            o->state = o->state + 1;
        } else if (r == 2) {
            o->state = 1000;
        }
        break;
    case 6:
        sub_0204c19c();
        sub_0204c1b4();
        func_ov02_0224D938();
        o->state = o->state + 1;
        break;
    case 7:
        r = func_ov02_0224DB78();
        if (r == 1) {
            sub_02054854(0x4e);
            sub_0205488c(0x41);
            sub_020548ac(0xf);
            sub_0204c19c();
            sub_0204c1b4();
            func_ov02_02227E30(0);
            o->state = o->state + 1;
        } else if (r == 2) {
            o->state = 1000;
        }
        break;
    case 8:
        r = data_0216C0F8.unk1;
        if (r == 1) {
            sub_0202de40();
            sub_0202de5c();
            q = func_ov02_02228C70();
            if (q[0x74c1] == 1) {
                o->state = 6;
                return;
            }
            sub_0203e8ec(-0x7fe5, q[0x703d]);
            o->state = 1000;
        } else if (r == 2) {
            o->state = 1000;
        }
        break;
    case 1000:
        sub_0205b32c();
        sub_0204c19c();
        sub_0204c1b4();
        o->state = o->state + 1;
        break;
    case 1001:
        if (sub_0205b318() == 0) return;
        sub_0202de40();
        sub_0202de5c();
        sub_0202a610(1);
        sub_0202a610(0x13);
        func_ov00_022036F4();
        sub_0204c1cc();
        sub_0204c1e4();
        sub_0202e000(0, 0, 4);
        sub_0202e088(0, 0, 4);
        o->w20 = 0x20;
        o->state = 1002;
        break;
    case 1002:
        sub_0203e8ec(-0x7fee, 1);
        sub_020823d8(o);
        sub_0203e548();
        func_ov00_022034D0();
        break;
    }
}

/* 0x02053D9C */
void func_arm9_02053D9C(u8 v)
{
    data_0216C0F8.unk1 = v;
}

/* 0x02053DAC */
u8 func_arm9_02053DAC(void)
{
    return data_0216C0F8.unk1;
}

/* 0x02053DBC */
void func_arm9_02053DBC(void)
{
    s32 i;
    DigimonData *p;
    s32 j;
    i = 0;
    do {
        data_0216C104[i] = 0;
        i++;
    } while (i < 5);
    p = g_arm9_0216C178;
    j = 0;
    do {
        g_arm9_0216C130[j].id = 0;
        p->id = 0;
        g_arm9_0216C118[j].id = 0;
        g_arm9_0216C160[j].id = 0;
        j++;
        p++;
    } while (j < 3);
}

/* 0x02053E28 */
void *func_arm9_02053E28(void)
{
    return data_0216C104;
}

/* 0x02053E34 */
void func_arm9_02053E34(u32 *src) {
    s32 i = 0;
    do {
        data_0216C104[i] = *src;
        i = i + 1;
        src = src + 1;
    } while (i < 5);
}

/* 0x02053E58 */
DigimonData *func_arm9_02053E58(s8 a)
{
    return &g_arm9_0216C178[a];
}

/* 0x02053E6C */
DigimonData *func_arm9_02053E6C(s32 x)
{
    s32 i;
    DigimonData *p;
    p = g_arm9_0216C178;
    for (i = 0; i < 3; i++) {
        if (x == p->id) {
            return &g_arm9_0216C178[i];
        }
        p++;
    }
    return 0;
}

/* 0x02053EAC */
void func_arm9_02053EAC(s8 p0, const void *p1)
{
    sub_0201a0e8(&g_arm9_0216C178[p0], p1, sizeof(DigimonData));
}

/* 0x02053EC8 */
u16 func_arm9_02053EC8(s32 a)
{
    s32 i;
    SlotRec *p;
    p = g_arm9_0216C130;
    i = 0;
    do {
        if (p->id == a) {
            return p->value;
        }
        i++;
        p++;
    } while (i < 3);
    return 0xffff;
}

/* 0x02053F00 */
s32 func_arm9_02053F00(s32 a, u16 b)
{
    s32 i;
    SlotRec *p;
    p = g_arm9_0216C130;
    for (i = 0; i < 3; i++) {
        if (p->id == 0) {
            p->id = a;
            p->value = b;
            return 1;
        }
        p++;
    }
    return 0;
}

/* 0x02053F40 */
u16 func_arm9_02053F40(s32 a)
{
    s32 i;
    SlotRec *p;
    p = g_arm9_0216C118;
    i = 0;
    do {
        if (p->id == a) {
            return p->value;
        }
        i++;
        p++;
    } while (i < 3);
    return 0xffff;
}

/* 0x02053F78 */
s32 func_arm9_02053F78(s32 a, u16 b)
{
    s32 i;
    SlotRec *p;
    p = g_arm9_0216C118;
    for (i = 0; i < 3; i++) {
        if (p->id == 0) {
            p->id = a;
            p->value = b;
            return 1;
        }
        p++;
    }
    return 0;
}

/* 0x02053FB8 */
u16 func_arm9_02053FB8(s32 a)
{
    s32 i;
    SlotRec *p;
    p = g_arm9_0216C160;
    i = 0;
    do {
        if (p->id == a) {
            return p->value;
        }
        i++;
        p++;
    } while (i < 3);
    return 0xffff;
}

/* 0x02053FF0 */
s32 func_arm9_02053FF0(s32 a, u16 b)
{
    s32 i;
    SlotRec *p;
    p = g_arm9_0216C160;
    for (i = 0; i < 3; i++) {
        if (p->id == 0) {
            p->id = a;
            p->value = b;
            return 1;
        }
        p++;
    }
    return 0;
}

/* 0x02054030 */
u8 func_arm9_02054030(s32 i)
{
    return tbl_0216C5A4.v[i];
}

/* 0x02054040 */
void func_arm9_02054040(s32 i, u8 v)
{
    tbl_0216C5A4.v[i] = v;
}

/* 0x02054050 */
void func_arm9_02054050(u16 a) {
    s32 r = sub_0205ecc8(a, 1);
    if (r == 0) {
        return;
    }
    sub_0203ec28(a);
}

/* 0x02054074 */
void func_arm9_02054074(void)
{
    u8 i = 0;
    do {
        g_arm9_0216C0FA[i] = 0xffff;
        i++;
    } while (i < 5);
}
