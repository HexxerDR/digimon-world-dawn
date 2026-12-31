/* arm9 0x020D49C8-0x020D5760, 14 functions: the scrolling friend list, one task.
 * Built from src\arm9\func_<ADDR>.c; functions are in ROM order. */
#include "types.h"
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

/* one line of the list */
typedef struct {
    s16 id; /* < 0 = end */
    u16 name[8];
} Friend020D49C8; /* 0x12 */

/* work area of the task 020D4D74 */
typedef struct {
    u8 unk0[0x10];
    void (*destroy)(void); /* 0x10 */
    u8 unk14[8];
    s32 state;  /* 0x1c */
    s32 result; /* 0x20 */
    s32 active; /* 0x24 */
    s8 gfx;     /* 0x28: < 0 = none */
    u8 win0;    /* 0x29: 0xff = none */
    u8 win1;    /* 0x2a */
    u8 unk2b;
    s32 sprites; /* 0x2c: -1 = none */
    s16 cursor;  /* 0x30 */
    s16 top;     /* 0x32 */
    s16 row;     /* 0x34 */
    u8 unk36[2];
    Friend020D49C8 *list; /* 0x38: 16 lines */
    s32 count;   /* 0x3c */
} Work020D49C8;

Work020D49C8 *func_arm9_020D49C8(void);
void func_arm9_020D49EC(void);
void func_arm9_020D4A44(void);
s32 func_arm9_020D4A64(void);
s32 func_arm9_020D4A80(void);
u16 *func_arm9_020D4A90(void);
s32 func_arm9_020D4AC0(void);
void func_arm9_020D4AD0(s32 k);
void func_arm9_020D4B88(Work020D49C8 *o);
void func_arm9_020D4CF4(void);
void func_arm9_020D4D74(void);
void func_arm9_020D532C(Work020D49C8 *o);
void func_arm9_020D546C(Work020D49C8 *o);
void func_arm9_020D54BC(Work020D49C8 *o);

/* .rodata */
const Box8 g_arm9_0211C054 = {13, 5, 14, 2};        /* lines that can be touched */
const Box8 g_arm9_0211C058 = {4, 5, 12, 2};         /* box of the first name */
const Rect16 g_arm9_0211C05C = {11, 24, 21, 24};

/* .data */
u16 g_arm9_0212EB58[4] = {0x0024, 0x0031, 0x0031, 0xffff};
SpriteEntry g_arm9_0212EB60[14] = {
    {0x213, 200, 28, 0, 0, 0, 0, 4, -1, 0},
    {0x16e, 8, 192, 2, 0, 0, 0, 0, -1, 0},
    {0x17b, 88, 144, 1, 0, 0, 0, 0, -1, 0},
    {0x15f, 104, 40, 3, 0, 0, 1, 0, -1, 0},
    {0x15f, 216, 40, 3, 0, 0, 1, 2, -1, 0},
    {0x161, 156, 32, 3, 0, 0, 1, 0, -1, 0},
    {0x161, 156, 136, 3, 0, 0, 1, 1, -1, 0},
    {0x15c, 232, 32, 3, 0, 0, 1, 0, -1, 0},
    {0x203, 104, 40, 4, 0, 0, 1, 0, 1, 0},
    {0x203, 104, 56, 4, 0, 0, 1, 0, 1, 0},
    {0x203, 104, 72, 4, 0, 0, 1, 0, 1, 0},
    {0x203, 104, 88, 4, 0, 0, 1, 0, 1, 0},
    {0x203, 104, 104, 4, 0, 0, 1, 0, 1, 0},
    {0x203, 104, 120, 4, 0, 0, 1, 0, 1, 0},
};

/* .bss: id of the task */
u32 g_arm9_021F8160;

/* 0x020D49C8 */
Work020D49C8 *func_arm9_020D49C8(void)
{
    if (g_arm9_021F8160 != 0) {
        return sub_02082478(g_arm9_021F8160);
    }
    return 0;
}

/* 0x020D49EC */
void func_arm9_020D49EC(void)
{
    Work020D49C8 *o = sub_02082320(func_arm9_020D4D74, 0x110);
    o->destroy = func_arm9_020D4CF4;
    o->gfx = -1;
    o->win0 = 0xff;
    o->win1 = 0xff;
    o->sprites = -1;
    func_arm9_020D4B88(o);
    g_arm9_021F8160 = sub_020824b8(o);
}

/* 0x020D4A44 */
void func_arm9_020D4A44(void)
{
    if (g_arm9_021F8160 != 0) {
        sub_020823e8(g_arm9_021F8160);
    }
}

/* 0x020D4A64 */
s32 func_arm9_020D4A64(void)
{
    return g_arm9_021F8160 == 0;
}

/* 0x020D4A80 */
s32 func_arm9_020D4A80(void)
{
    Work020D49C8 *p;
    p = func_arm9_020D49C8();
    return p->cursor;
}

/* 0x020D4A90 */
u16 *func_arm9_020D4A90(void)
{
    Work020D49C8 *p = func_arm9_020D49C8();

    if (p->list != 0) {
        return p->list[p->cursor].name;
    }
    return g_arm9_0212EB58;
}

/* 0x020D4AC0 */
s32 func_arm9_020D4AC0(void)
{
    Work020D49C8 *p;
    p = func_arm9_020D49C8();
    return p->result;
}

/* 0x020D4AD0 */
void func_arm9_020D4AD0(s32 k)
{
    Work020D49C8 *o = func_arm9_020D49C8();
    if (k == 1) {
        o->active = 0;
        sub_020cfc44(o->sprites, 3, 1, 1);
        sub_020cfc44(o->sprites, 4, 3, 1);
        sub_020cfd94(o->sprites, 1);
        sub_020cfd94(o->sprites, 2);
    } else if (k == 2) {
        o->active = 1;
        sub_020cfc44(o->sprites, 3, 0, -1);
        sub_020cfc44(o->sprites, 4, 2, -1);
        sub_020cfd04(o->sprites, 1);
        sub_020cfd04(o->sprites, 2);
    }
}

/* 0x020D4B88 */
void func_arm9_020D4B88(Work020D49C8 *o)
{
    WindowDesc a;
    WindowDesc b;

    o->cursor = 0;
    o->top = 0;
    o->row = 0;
    o->gfx = sub_0204e95c(0x99, -1, 2);
    a.unk0 = 3;
    a.unk4 = 0xb;
    a.unk8 = 0;
    a.unkC = o->gfx;
    a.unk10 = 0xb;
    a.unk14 = 0x18;
    a.unk18 = 0x15;
    a.unk1C = 0x18;
    a.unk20 = 0;
    a.unk22 = 0;
    a.unk24 = 0xffff;
    a.unk26 = 0x120;
    a.unk28 = 0xffff;
    a.unk2C = 0;
    o->win0 = sub_0204f510(&a);
    b.unk0 = 3;
    b.unk4 = 0x19;
    b.unk8 = 0x12;
    b.unkC = o->gfx;
    b.unk10 = 0x19;
    b.unk14 = 0x12;
    b.unk18 = 9;
    b.unk1C = 2;
    b.unk20 = 0;
    b.unk22 = 0;
    b.unk24 = 0xffff;
    b.unk26 = 0x12;
    b.unk28 = 0xffff;
    b.unk2C = 0;
    o->win1 = sub_0204f510(&b);
    o->sprites = sub_020cf314(g_arm9_0212EB60, 0xe, 0, 1);
    o->result = 0;
    func_arm9_020D532C(o);
    func_arm9_020D54BC(o);
    sub_020cfe24(o->sprites, 5, 999, 0);
    sub_020cfe24(o->sprites, 6, 999, 0);
    o->state = 0;
}

/* 0x020D4CF4 */
void func_arm9_020D4CF4(void)
{
    Work020D49C8 *o = sub_0208245c();
    if (o->win0 != 0xff) {
        sub_0204f99c(o->win0);
        o->win0 = 0xff;
    }
    if (o->win1 != 0xff) {
        sub_0204f99c(o->win1);
        o->win1 = 0xff;
    }
    if (o->gfx >= 0) {
        sub_0204f384(o->gfx);
        o->gfx = -1;
    }
    if (o->sprites >= 0) {
        sub_020cf6bc(o->sprites);
        o->sprites = -1;
    }
    g_arm9_021F8160 = 0;
}

/* 0x020D4D74 */
void func_arm9_020D4D74(void)
{
    Work020D49C8 *o;
    Box8 col;
    s32 flags;
    s32 r8;
    s32 sb;
    s32 d;
    s16 q;
    float unit;
    s16 oh34;
    s16 oh32;
    u32 r4;
    u32 r5;

    o = sub_0208245c();
    o->result = 0;
    flags = 0;
    if (o->active == 0) {
        return;
    }
    if (o->count <= 6) {
        sub_020cfd94(o->sprites, 7);
    } else {
        sub_020cfd04(o->sprites, 7);
    }
    r8 = o->cursor;

    if (sub_0208113c() != 0) {
        r5 = sub_0208118c();
        r4 = sub_0208119c();
        col = g_arm9_0211C054;
        sb = sub_020ccd2c(col, 6, r5, r4);
        if (o->count < 6) {
            if (sb >= o->count) {
                sb = -1;
            }
        }
        if (sub_0208114c() != 0) {
            switch (sub_020cfb40(o->sprites, -1, r5, r4)) {
            case 0:
            case 3:
            case 4:
                break;
            case 1:
                flags |= 2;
                break;
            case 2:
                flags |= 1;
                break;
            case 5:
                if (o->top > 0) {
                    o->top--;
                    flags |= 0x200;
                    o->cursor--;
                }
                break;
            case 6:
                if (o->top < o->count - 6) {
                    o->top++;
                    flags |= 0x200;
                    o->cursor++;
                }
                break;
            default:
                break;
            }
        }
        if (flags == 0 && sb >= 0) {
            flags |= 0x100;
            o->cursor = (s16)(o->top + sb);
        }
        if (flags == 0 && o->count > 6 && r5 >= 0xe8 && r5 <= 0xf8 && r4 >= 0x20 && r4 <= 0x90) {
            r5 = (u32)(o->count - 6);
            unit = 96.0f / (s32)r5; /* pixels of the scroll bar per line */
            q = (s16)((s32)(r4 - 0x28) / unit);
            if (q < 0) {
                q = 0;
            }
            if (q > (s32)r5) {
                q = (s16)r5;
            }
            d = o->cursor - o->top;
            flags |= 0x200;
            o->top = q;
            o->cursor = (s16)(q + d);
        }
    } else {
        if (sub_02080abc() & 2) {
            flags |= 2;
        } else if (sub_02080abc() & 0x400) {
            flags |= 1;
        } else if (sub_020ccbdc(0x40, o->cursor == 0)) {
            flags |= 8;
        } else if (sub_020ccbdc(0x80, o->cursor == o->count - 1)) {
            flags |= 0x10;
        } else if (sub_02080aec() & 0x20) {
            flags |= 0x20;
        } else if (sub_02080aec() & 0x10) {
            flags |= 0x40;
        }
    }

    if (flags & 2) {
        sub_0204bfa4(3);
        o->result = 2;
        return;
    }
    if (flags & 1) {
        sub_0204bfa4(1);
        o->result = 1;
        return;
    }

    if (flags != 0) {
        oh34 = o->row;
        oh32 = o->top;
        if (flags & 8) {
            o->cursor = (s16)((o->cursor + o->count - 1) % o->count);
        } else if (flags & 0x10) {
            o->cursor = (s16)((o->cursor + o->count + 1) % o->count);
        } else if (flags & 0x20) {
            if (o->count <= 6) {
                if (o->cursor != 0) {
                    o->cursor = 0;
                }
            } else {
                d = o->cursor - oh32;
                if (oh32 == 0) {
                    d = 0;
                } else {
                    o->top = (s16)(oh32 - 6);
                    if (o->top < 0) {
                        o->top = 0;
                    }
                }
                o->cursor = (s16)(o->top + d);
            }
        } else if (flags & 0x40) {
            if (o->count <= 6) {
                if (o->cursor != o->count - 1) {
                    o->cursor = (s16)(o->count - 1);
                }
            } else {
                d = o->cursor - oh32;
                if (oh32 == o->count - 6) {
                    d = 5;
                } else {
                    o->top = (s16)(oh32 + 6);
                    if (o->top >= o->count - 6) {
                        o->top = (s16)(o->count - 6);
                    }
                }
                o->cursor = (s16)(o->top + d);
            }
        }

        if (o->cursor < o->top || o->cursor >= o->top + 6) {
            if (o->cursor < o->top) {
                o->top = o->cursor;
            } else if (o->cursor >= o->top + 6) {
                o->top = (s16)(o->cursor - 5);
            }
        }

        if (o->cursor < o->top || o->cursor >= o->top + 6) {
            if (o->cursor < o->top) {
                o->row = 0;
            } else if (o->cursor >= o->top + 6) {
                o->row = 5;
            }
        } else {
            o->row = (s16)(o->cursor - o->top);
        }

        if (oh34 != o->row) {
            sub_020cfec4(o->sprites, 3, o->row * 16 + 0x28, 1);
            sub_020cfec4(o->sprites, 4, o->row * 16 + 0x28, 1);
        }
        if (oh32 != o->top || (flags & 0x200)) {
            func_arm9_020D54BC(o);
        }

        flags = o->count;
        if (flags > 6) {
            sub_020cfec4(o->sprites, 7, (s32)(96.0f * o->top / (flags - 6)) + 0x20, 1);
        }

        if (!(oh34 == o->row && r8 == o->cursor)) {
            sub_0204bfa4(0);
        }
    }

    if (o->top == 0) {
        sub_020cfe24(o->sprites, 5, 0x3e7, 0);
    } else {
        sub_020cfe24(o->sprites, 5, 0x9c, 0);
    }
    if (o->top >= o->count - 6) {
        sub_020cfe24(o->sprites, 6, 0x3e7, 0);
    } else {
        sub_020cfe24(o->sprites, 6, 0x9c, 0);
    }
}

/* 0x020D532C */
void func_arm9_020D532C(Work020D49C8 *o)
{
    s32 i;
    s32 cnt;
    FriendName name;
    u16 *r;

    if (o->list != 0) {
        func_arm9_020D546C(o);
    }
    o->count = 0;
    o->list = HeapAlloc(0x120, 4);
    for (i = 0; i < 0x10; i++) {
        o->list[i].id = -1;
    }
    cnt = 0;
    for (i = 0; i < 0x10; i++) {
        if (sub_020dce94(g_021357C8.unk20, i) >= 1) {
            sub_020dca88(g_021357C8.unk20, i, &name);
            o->list[cnt].id = name.kind & 0xf;
            r = sub_020df8c8(name.text, o->list[cnt].name, name.length);
            *r = 0xffff;
            cnt++;
        }
    }
    o->count = cnt;
    o->cursor = 0;
    o->top = 0;
    o->row = 0;
}

/* 0x020D546C */
void func_arm9_020D546C(Work020D49C8 *o)
{
    if (o->list != 0) {
        HeapFree(o->list);
        o->list = 0;
    }
    o->count = 0;
    o->cursor = 0;
    o->top = 0;
    o->row = 0;
}

/* 0x020D54BC */
void func_arm9_020D54BC(Work020D49C8 *o)
{
    u16 buf[8];
    Box8 col;
    u16 *p;
    u16 *q;
    s32 i;
    s32 h;
    u16 acc;

    col = g_arm9_0211C058;
    acc = 0;
    if (o->win0 != 0xff) {
        sub_0204ff5c(o->win0, o->gfx, g_arm9_0211C05C, 0, 0);
        if (o->list == 0) {
            return;
        }
        h = o->top;
        i = 0;
        while (i < 6 && h + i < o->count) {
            if (o->list[h + i].id < 0) {
                break;
            }
            sub_02051a04(o->win0, col.x, col.y, col.w, col.h, o->list[h + i].name, acc, 2, 3, 2, 0);
            acc = acc + col.w * col.h;
            switch (o->list[h + i].id) {
            case 0:
                sub_020cfc44(o->sprites, i + 8, 0, 1);
                sub_020cfe24(o->sprites, i + 8, 0x68, 0);
                break;
            case 1:
                sub_020cfc44(o->sprites, i + 8, 1, 1);
                sub_020cfe24(o->sprites, i + 8, 0x68, 0);
                break;
            case 2:
                sub_020cfc44(o->sprites, i + 8, 2, 1);
                sub_020cfe24(o->sprites, i + 8, 0x68, 0);
                break;
            }
            col.y += col.h;
            i = i + 1;
        }
        while (i < 6) {
            sub_020cfe24(o->sprites, i + 8, 0x3e7, 0);
            i = i + 1;
        }
    }
    if (o->win1 == 0xff) {
        return;
    }
    p = sub_0203d86c(o->count, 2, buf, 0);
    p[0] = 0xb;
    p[1] = 0;
    q = sub_0203d86c(0x10, 2, p + 2, 0);
    q[0] = 0xffff;
    sub_02051940(o->win1, 0, 0, 6, 2, buf, 0, 4, 2);
}
