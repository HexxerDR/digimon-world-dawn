/* ov03_0224a320: hands out runs of sprite entries for the Wi-Fi setup screen and changes them (cell.c of Nintendo's DWC utility). A cell
 * is a run of neighbouring entries. Each screen has 32 of them and the entries 64 to 127 of its sprite table. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define CELLS 32
#define FIRST_ENTRY 64
#define LAST_ENTRY 127
#define IRQ_VBLANK 1
#define EFFECT_HIDDEN 0x200 /* GX_OAM_EFFECT_NODISPLAY */

typedef struct {
    Ov03Cell cells[CELLS];
    Ov03Cell head; /* 0x200: head and tail stand for the ends of the table */
    Ov03Cell tail; /* 0x210 */
    Ov03List *used; /* 0x220: from the first entry to the last */
    Ov03Stack *unused;
} Ov03CellScreen;

Ov03CellScreen *data_02253B94;

/* The SDK's G2_SetOBJEffect as it stands in nitro/gx/g2_oam.h: rsParam counts only for the affine effects (0x0224A560 tests for them).
 * Ov03SetObjEffect in ov03_util.h leaves the test out; its users pass constants. */
static inline void SetObjEffect(Ov03Oam *oam, s32 effect, s32 rsParam)
{
    if (effect != 0x100 && effect != 0x300) {
        oam->attr01 = (oam->attr01 & ~0x3e000300) | effect;
    } else {
        oam->attr01 = (oam->attr01 & ~0x3e000300) | effect | (rsParam << 25);
    }
}

/* 0x0224A87C DWCi_CELLlInit */
void func_ov03_0224A87C(void)
{
    s32 i;

    data_02253B94 = func_ov03_0224BB24(sizeof(Ov03CellScreen) * 2, 4);
    for (i = 0; i < 2; i++) {
        data_02253B94[i].unused = func_ov03_0224AB98(CELLS, data_02253B94[i].cells, sizeof(Ov03Cell));
        data_02253B94[i].used = func_ov03_0224C46C();
        data_02253B94[i].head.oam = func_ov03_0224C4A0(i, FIRST_ENTRY);
        data_02253B94[i].tail.oam = func_ov03_0224C4A0(i, LAST_ENTRY) + 1;
        func_ov03_0224C3AC(data_02253B94[i].used, &data_02253B94[i].head);
        func_ov03_0224C3BC(data_02253B94[i].used, &data_02253B94[i].tail);
    }
}

/* 0x0224A82C DWCi_CELLlEnd */
void func_ov03_0224A82C(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        func_ov03_0224C448(data_02253B94[i].used);
        func_ov03_0224AB74(data_02253B94[i].unused);
    }
    func_ov03_0224BAD4(&data_02253B94);
}

/* 0x0224A6B8 DWCi_CELLlForm (public code, no C of ours): the first gap that is large enough, from the front or from the back */
Ov03Cell *func_ov03_0224A6B8(s32 screen, s32 count, s32 fromFront)
{
    Ov03Cell *cell = func_ov03_0224AABC(data_02253B94[screen].unused);
    Ov03Cell *position;
    u32 irq = sub_020039bc(IRQ_VBLANK);

    if (fromFront) {
        position = &data_02253B94[screen].head;
        while (position != &data_02253B94[screen].tail) {
            Ov03Cell *next = position->next;
            Ov03Oam *end = position->oam + position->count;

            if (end + count <= next->oam) {
                cell->oam = end;
                func_ov03_0224C3CC(next, cell);
                break;
            }
            position = next;
        }
        if (position == &data_02253B94[screen].tail) {
            sub_02006fdc();
        }
    } else {
        position = &data_02253B94[screen].tail;
        while (position != &data_02253B94[screen].head) {
            Ov03Cell *prev = position->prev;
            Ov03Oam *start = position->oam - count;

            if (start >= prev->oam + prev->count) {
                cell->oam = start;
                func_ov03_0224C3CC(position, cell);
                break;
            }
            position = prev;
        }
        if (position == &data_02253B94[screen].head) {
            sub_02006fdc();
        }
    }
    sub_02003a04(irq);
    cell->count = count;
    return cell;
}

/* 0x0224A62C DWCi_CELLlDelete */
void func_ov03_0224A62C(Ov03Cell *cell)
{
    Ov03Oam *oam = cell->oam;
    s32 screen = 0;
    s32 i;

    for (i = 0; i < cell->count; i++, oam++) {
        SetObjEffect(oam, EFFECT_HIDDEN, 0);
    }
    func_ov03_0224C408(cell);
    if (cell >= data_02253B94[1].cells) {
        screen = 1;
    }
    func_ov03_0224AB14(data_02253B94[screen].unused, cell);
}

/* 0x0224A620 DWCi_CELLlGetObj */
Ov03Oam *func_ov03_0224A620(Ov03Cell *cell, s32 index)
{
    return &cell->oam[index];
}

/* 0x0224A618 DWCi_CELLlGetObjNum */
s32 func_ov03_0224A618(Ov03Cell *cell)
{
    return cell->count;
}

/* 0x0224A560 DWCi_CELLlSetEffect */
void func_ov03_0224A560(Ov03Cell *cell, s32 index, s32 effect, s32 rsParam)
{
    Ov03Oam *oam = cell->oam;
    s32 i;

    if (index >= 0) {
        SetObjEffect(&oam[index], effect, rsParam);
        return;
    }
    for (i = 0; i < cell->count; i++) {
        SetObjEffect(&oam[i], effect, rsParam);
    }
}

/* 0x0224A4D8 DWCi_CELLlSetPalette */
void func_ov03_0224A4D8(Ov03Cell *cell, s32 index, s32 mode, s32 cParam)
{
    Ov03Oam *oam = cell->oam;
    s32 i;

    if (index >= 0) {
        Ov03SetObjMode(&oam[index], mode, cParam);
        return;
    }
    for (i = 0; i < cell->count; i++) {
        Ov03SetObjMode(&oam[i], mode, cParam);
    }
}

/* 0x0224A3CC DWCi_CELLlSetPosition (public code, no C of ours): the others keep their distance from the first */
void func_ov03_0224A3CC(Ov03Cell *cell, s32 index, s32 x, s32 y)
{
    Ov03Oam *oam = cell->oam;
    s32 i;
    s32 firstX, firstY, entryX, entryY, dx, dy;

    if (index >= 0) {
        Ov03SetObjPosition(&oam[index], x, y);
    } else {
        Ov03GetObjPosition(&oam[0], (u32 *)&firstX, (u32 *)&firstY);
        Ov03SetObjPosition(&oam[0], x, y);
        dx = x - firstX;
        dy = y - firstY;
        for (i = 1; i < cell->count; i++) {
            Ov03GetObjPosition(&oam[i], (u32 *)&entryX, (u32 *)&entryY);
            Ov03SetObjPosition(&oam[i], entryX + dx, entryY + dy);
        }
    }
}

/* 0x0224A358 DWCi_CELLlSetPriority */
void func_ov03_0224A358(Ov03Cell *cell, s32 index, s32 priority)
{
    Ov03Oam *oam = cell->oam;
    s32 i;

    if (index >= 0) {
        Ov03SetObjPriority(&oam[index], priority);
        return;
    }
    for (i = 0; i < cell->count; i++) {
        Ov03SetObjPriority(&oam[i], priority);
    }
}

/* 0x0224A320 DWCi_CELLlGetPosition */
void func_ov03_0224A320(Ov03Cell *cell, s32 index, s32 *x, s32 *y)
{
    Ov03GetObjPosition(&cell->oam[index], (u32 *)x, (u32 *)y);
}
