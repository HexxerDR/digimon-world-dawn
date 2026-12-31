/* From src\ov06\func_<ADDR>.c: ov06_02292dc4, 6 functions 0x02292DC4-0x022930E8.
 * Bodies are unchanged. Blocks "CLASH n" are switched off: solve them by hand, see the report. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/ov06.h"
#include "shared/ov14.h"
#include "shared/arm9_args.h"

/* Own data: .bss 0x02298B4C, the task id */
s32 g_02298b4c;

/* The task object of 02292E84 */
typedef struct { u8 pad0[0x10]; void *f10; u8 pad14[8]; s32 f1c; u8 *f20; s32 f24; s32 f28; s32 f2c; s32 f30; } Obj02292DE8;

/* Own functions (the others stand in the shared headers) */
Obj02292DE8 *func_ov06_02292DC4(void);
void func_ov06_02292E54(Obj02292DE8 *p);
void func_ov06_02292E68(void);
void func_ov06_02292E84(void);

/* 0x02292DC4 */
Obj02292DE8 *func_ov06_02292DC4(void)
{
    if (g_02298b4c != 0) {
        return sub_02082478(g_02298b4c);
    }
    return 0;
}

/* 0x02292DE8 */
void func_ov06_02292DE8(void *a)
{
    Obj02292DE8 *o = sub_02082320(func_ov06_02292E84, 0x110);
    o->f10 = func_ov06_02292E68;
    o->f20 = a;
    o->f24 = -1;
    func_ov06_02292E54(o);
    g_02298b4c = sub_020824b8(o);
}

/* 0x02292E38 */
s32 func_ov06_02292E38(void)
{
    return g_02298b4c == 0;
}

/* 0x02292E54 */
void func_ov06_02292E54(Obj02292DE8 *p)
{
    p->f1c = 0;
    p->f2c = 0;
    p->f30 = 0;
}

/* 0x02292E68 */
void func_ov06_02292E68(void)
{
    sub_0208245c();
    g_02298b4c = 0;
}

/* 0x02292E84 */
void func_ov06_02292E84(void)
{
    Obj02292DE8 *o = func_ov06_02292DC4();
    s32 r;
    switch (o->f1c) {
    case 0:
        func_ov06_02290DF0(o->f20, o->f30, o->f2c);
        o->f1c = 5;
        return;
    case 5:
        func_ov06_02290058(o->f20, 8, 10, 0);
        func_ov06_02290138(o->f24);
        o->f1c = 10;
        return;
    case 10:
        if ((sub_02080aac() & 0xf0) == 0 && sub_0208113c() == 0) {
            if (o->f28 > 0) {
                o->f28 = o->f28 - 1;
            }
        } else {
            o->f28 = 10;
        }
        if (o->f28 == 0) {
            r = func_ov06_02290EF4();
            if (r != o->f24) {
                func_ov06_02290138(r);
                o->f24 = r;
            }
        }
        r = func_ov06_02290EE4();
        if (r == 4) {
            o->f1c = 100;
            return;
        }
        if ((u32)(r - 1) > 2) {
            return;
        }
        o->f2c = func_ov06_02290F30();
        o->f30 = func_ov06_02290F5C();
        if (o->f20 != 0) {
            func_ov06_0228CEBC();
            func_ov06_0228CE1C();
        }
        if (r == 1) {
            sub_020cd894(o->f20, o->f2c);
        } else if (r == 2) {
            sub_020cd978(o->f2c);
        } else if (r == 3) {
            sub_020cdea4(o->f2c);
            o->f2c = 0;
        }
        sub_0204bfa4(0x8b);
        if (o->f20 != 0) {
            func_ov06_0228CE64(o->f20 + 0x30, g_021357C8.items);
            func_ov06_0228CDA8(o->f20 + 0x50, g_021357C8.digimon, 1);
        }
        func_ov06_02290EA8();
        o->f1c = 20;
        return;
    case 20:
        if (func_ov06_02290EC8() == 0) {
            return;
        }
        func_ov06_02290128();
        func_ov06_02290138(-1);
        o->f24 = -1;
        o->f1c = 30;
        return;
    case 30:
        func_ov06_02290DF0(o->f20, o->f30, o->f2c);
        o->f1c = 10;
        return;
    case 100:
        func_ov06_022900EC();
        func_ov06_02290EA8();
        o->f1c = 110;
        return;
    case 110:
        if (func_ov06_0229010C() == 0) {
            return;
        }
        if (func_ov06_02290EC8() == 0) {
            return;
        }
        sub_020823e8(g_02298b4c);
        return;
    }
}
