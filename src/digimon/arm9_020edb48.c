/* arm9_020edb48: the lower screen panel of the selected Digimon and of a farm, and the task of the lid check.
 * 19 functions 0x020EDB48-0x020EE560. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_h.h"
#include "shared/globals.h"
#include "shared/globals_e.h"
#include "shared/heap.h"
#include "shared/structs_e.h"
#include "shared/structs_h.h"
#include "shared/arm9_lib_h.h"

extern u8 SDK_AUTOLOAD_DTCM_START[]; /* start of the DTCM, from the linker script */

/* the panel task */
typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);    /* destructor */
    u8 pad14[8];
    DigimonData *mon;     /* 0x1c */
    s32 w20;
    s32 object;           /* 0x24: of 02060560, -1 = none */
    s8 icons[6];          /* 0x28 */
    u8 pad2e[2];
    s8 winBase;           /* 0x30 */
    u8 winTitle;          /* 0x31 */
    u8 winMon;            /* 0x32 */
    u8 winFarm;           /* 0x33 */
    s8 farmIcons[2];      /* 0x34 */
    s32 mode;             /* 0x38 */
} Task020EDB48;

/* the lid task */
typedef struct {
    u8 pad0[0x10];
    void (*f10)(void);
    u8 pad14[8];
    s16 wait;             /* 0x1c */
} Task020EE444;

void *func_arm9_020EDB48(void);
s32 func_arm9_020EDC28(void);
void func_arm9_020EDE20(Task020EDB48 *o);
void func_arm9_020EDE48(void);
void func_arm9_020EDE7C(void);
void func_arm9_020EDE88(Task020EDB48 *o);
void func_arm9_020EDF48(Task020EDB48 *o);
void func_arm9_020EE22C(Task020EDB48 *o);
void func_arm9_020EE344(Task020EDB48 *o);
void func_arm9_020EE380(Task020EDB48 *o);
void func_arm9_020EE3F0(Task020EDB48 *o);
void func_arm9_020EE4A8(void);
void func_arm9_020EE4FC(void);

u32 g_arm9_021FA8EC; /* the panel task */

/* 0x020EDB48 */
void *func_arm9_020EDB48(void)
{
    u32 v = g_arm9_021FA8EC;
    if (v != 0) {
        return sub_02082478(v);
    }
    return 0;
}

/* 0x020EDB6C */
void func_arm9_020EDB6C(void *mon)
{
    Task020EDB48 *o = sub_02082320(func_arm9_020EDE7C, 0x110);
    s32 i;

    o->f10 = func_arm9_020EDE48;
    o->mon = mon;
    o->winBase = -1;
    o->winTitle = 0xff;
    o->winMon = 0xff;
    o->winFarm = 0xff;
    o->object = -1;
    for (i = 0; i < 6; i++) {
        o->icons[i] = -1;
    }
    for (i = 0; i < 2; i++) {
        o->farmIcons[i] = -1;
    }
    func_arm9_020EDE20(o);
    g_arm9_021FA8EC = sub_020824b8(o);
}

/* 0x020EDC08 */
void func_arm9_020EDC08(void)
{
    if (g_arm9_021FA8EC != 0) {
        sub_020823e8(g_arm9_021FA8EC);
    }
}

/* 0x020EDC28 */
s32 func_arm9_020EDC28(void)
{
    return g_arm9_021FA8EC == 0;
}

/* 0x020EDC44 */
s32 func_arm9_020EDC44(void)
{
    s32 r = func_arm9_020EDC28();
    return r == 0;
}

/* 0x020EDC5C */
void func_arm9_020EDC5C(s32 mode)
{
    u16 *text;
    s32 farm;
    Task020EDB48 *o;

    text = 0;
    farm = -1;
    o = func_arm9_020EDB48();
    if (o->mode == mode) return;
    sub_0204fe74(o->winFarm, 0x15, 7, 9, 2, 0xffff);
    if (o->farmIcons[1] >= 0) {
        sub_020502c4(o->winFarm, o->farmIcons[1]);
        o->farmIcons[1] = -1;
    }
    switch (mode) {
    case 0:
        break;
    case 1:
        text = sub_0203deb4(0x12);
        farm = -1;
        break;
    case 2:
        text = sub_020cd308(&g_021357C8.farms[0]);
        farm = 0;
        break;
    case 3:
        text = sub_020cd308(&g_021357C8.farms[1]);
        farm = 1;
        break;
    case 4:
        text = sub_020cd308(&g_021357C8.farms[2]);
        farm = 2;
        break;
    case 5:
        text = sub_020cd308(&g_021357C8.farms[3]);
        farm = 3;
        break;
    case 6:
        text = sub_0203deb4(0x13);
        farm = -1;
        break;
    }
    if (text != 0) {
        sub_02051724(o->winFarm, 0x15, 0, 9, 2, text, 0x12, 2, 0x84);
        if (farm >= 0 && farm <= 3) {
            o->farmIcons[1] = sub_0205014c(sub_020ccfbc(sub_020cd588(&g_021357C8.farms[farm])), 0xac, 0x4c, 2, 0, 0, 1, 0,
                                           o->winFarm, -1);
        }
    }
    o->mode = mode;
}

/* 0x020EDE20 */
void func_arm9_020EDE20(Task020EDB48 *o)
{
    o->w20 = 0;
    func_arm9_020EDE88(o);
    func_arm9_020EDF48(o);
    func_arm9_020EE22C(o);
}

/* 0x020EDE48 */
void func_arm9_020EDE48(void)
{
    Task020EDB48 *o = sub_0208245c();

    func_arm9_020EE3F0(o);
    func_arm9_020EE380(o);
    func_arm9_020EE344(o);
    g_arm9_021FA8EC = 0;
}

/* 0x020EDE7C */
void func_arm9_020EDE7C(void)
{
    sub_0208245c();
}

/* 0x020EDE88 */
void func_arm9_020EDE88(Task020EDB48 *o)
{
    WindowDesc c;

    o->winBase = sub_0204e8d4(0x97, -1, 1);
    c.unk0 = 0;
    c.unk4 = 0;
    c.unk8 = 0;
    c.unkC = o->winBase;
    c.unk10 = 0x20;
    c.unk14 = 0x18;
    c.unk18 = 0x20;
    c.unk1C = 0x18;
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0x2c;
    c.unk26 = 0xffff;
    c.unk28 = 0xffff;
    c.unk2C = 0;
    o->winTitle = sub_0204f510(&c);
    sub_02051724(o->winTitle, 2, 2, 0x16, 2, sub_0203deb4(0x164), 0, 2, 0x80);
}

/* 0x020EDF48 */
void func_arm9_020EDF48(Task020EDB48 *o)
{
    WindowDesc c;
    u16 buf[4];
    u16 *pb;
    s32 r;
    s32 i;
    s32 y;

    c.unk0 = 4;
    c.unk4 = 9;
    c.unk8 = 0x11;
    c.unkC = 0;
    c.unk10 = 9;
    c.unk14 = 0x11;
    c.unk18 = 0x10;
    c.unk1C = 2;
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0x20;
    c.unk26 = 0xffff;
    c.unk28 = 0xffff;
    c.unk2C = 0;
    o->winMon = sub_0204f510(&c);
    if (o->mon == 0) return;
    {
        s32 t = sub_020d2d58(g_021357C8.digimon, o->mon->id);
        if (t != 0xffff) {
            s32 h = sub_02060560(t, 0x80, 0x84, 0);
            o->object = h;
            sub_02066dcc(h, 1);
            sub_02062b9c(sub_02062338(o->object), 3);
        }
    }
    pb = buf;
    r = sub_020cce9c(o->mon);
    sub_02051724(o->winMon, 0, 0, 8, 2, sub_020ccee8(o->mon), 0, 1, 0x80);
    o->icons[0] = sub_0205014c(0x93, 0x90, 0x98, 0, 0, 0, 1, sub_020cce50(o->mon->stage, o->mon), o->winMon, -1);
    if (r != -1) {
        sub_02050304(o->winMon, o->icons[0], 0x8c, 0x98);
        sub_02050368(o->winMon, o->icons[0], r);
    }
    o->icons[1] = sub_0205014c(0x93, 0x90, 0x98, 0, 0, 1, 1, sub_020cce24(o->mon->unk1A), o->winMon, -1);
    o->icons[2] = sub_0205014c(0x1ef, 0x90, 0x98, 0, 0, 0, 1, 0, o->winMon, -1);
    if (r == -1) {
        u16 *p = sub_0203d86c(o->mon->level, 2, pb, 0);
        *p = 0xffff;
        sub_02051724(o->winMon, 0xc, 1, 2, 1, buf, 0x16, 5, 2);
    }
    y = 0x60;
    for (i = 0; i < 3; i++) {
        o->icons[3 + i] = sub_0205014c(0x168, (s16)y, 0x60, 1, 0, 0x41, 1, 5, o->winMon, -1);
        y += 0x18;
    }
}

/* 0x020EE22C */
void func_arm9_020EE22C(Task020EDB48 *o)
{
    WindowDesc c;
    void *farm;

    c.unk0 = 4;
    c.unk4 = 0;
    c.unk8 = 7;
    c.unkC = 0;
    c.unk10 = 0;
    c.unk14 = 7;
    c.unk18 = 0x20;
    c.unk1C = 2;
    c.unk20 = 0;
    c.unk22 = 0;
    c.unk24 = 0x40;
    c.unk26 = 0xffff;
    c.unk28 = 0xffff;
    c.unk2C = 0;

    o->winFarm = sub_0204f510(&c);
    sub_02051724(o->winFarm, 2, 0, 9, 2, sub_020d2e7c(o->mon), 0, 2, 0x84);

    farm = sub_020cd7fc(o->mon->id);
    o->farmIcons[0] = -1;
    if (farm != 0) {
        o->farmIcons[0] = sub_0205014c(sub_020ccfbc(sub_020cd588(farm)), 0x14, 0x4c, 1, 0, 0, 1, 0, o->winFarm, -1);
    }
    o->farmIcons[1] = -1;
    o->mode = -1;
}

/* 0x020EE344 */
void func_arm9_020EE344(Task020EDB48 *o)
{
    if (o->winTitle != 0xff) {
        sub_0204f99c(o->winTitle);
        o->winTitle = 0xff;
    }
    if (o->winBase >= 0) {
        sub_0204f384(o->winBase);
        o->winBase = -1;
    }
}

/* 0x020EE380 */
void func_arm9_020EE380(Task020EDB48 *o)
{
    s32 i;

    if (o->object != -1) {
        sub_02061ca8(o->object);
        o->object = -1;
    }
    for (i = 0; i < 6; i++) {
        if (o->icons[i] >= 0) {
            sub_020502c4(o->winMon, o->icons[i]);
            o->icons[i] = -1;
        }
    }
    if (o->winMon != 0xff) {
        sub_0204f99c(o->winMon);
        o->winMon = 0xff;
    }
}

/* 0x020EE3F0 */
void func_arm9_020EE3F0(Task020EDB48 *o)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        if (o->farmIcons[i] >= 0) {
            sub_020502c4(o->winFarm, o->farmIcons[i]);
            o->farmIcons[i] = -1;
        }
    }
    if (o->winFarm != 0xff) {
        sub_0204f99c(o->winFarm);
        o->winFarm = 0xff;
    }
}

/* 0x020EE444 */
void func_arm9_020EE444(void)
{
    Task020EE444 *t;

    sub_0200d5a4(0);
    sub_0204bf38();
    sub_02080a80();
    sub_02080a9c(1);
    sub_02081110();
    sub_0208112c(1);
    t = sub_02082320(func_arm9_020EE4A8, 0x130);
    t->f10 = func_arm9_020EE4FC;
    t->wait = 8;
    D_0214C324 |= 8;
}

/* 0x020EE4A8 */
void func_arm9_020EE4A8(void)
{
    Task020EE444 *o;
    s32 v;
    s32 t;

    o = sub_0208245c();
    v = o->wait;
    if (v > 0) {
        o->wait = v - 1;
        return;
    }
    t = *(u16 *)0x027FFFA8 & 0x8000;
    t >>= 15;
    if (t != 0) {
        if ((D_0214C324 & 4) == 0) {
            return;
        }
    }
    sub_020823d8(sub_0208245c());
}

/* 0x020EE4FC */
void func_arm9_020EE4FC(void)
{
    sub_0200d5a4(1);
    sub_0204bf60();
    sub_02080a80();
    sub_02080a9c(0);
    sub_02081110();
    sub_0208112c(0);
    D_0214C324 = D_0214C324 & ~8;
}

/* 0x020EE53C */
void func_arm9_020EE53C(void)
{
    u8 *base;

    sub_02080b84();
    base = (u8 *)SDK_AUTOLOAD_DTCM_START;
    base = base + 0x3000;
    *(u32 *)(base + 0xFF8) |= 1;
}
