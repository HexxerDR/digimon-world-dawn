/* cell.c (ov03, 0x0224A320): hands out runs of sprite entries for the Wi-Fi setup screen and changes them (cell.c of Nintendo's DWC utility). A cell
 * is a run of neighbouring entries. Each screen has 32 of them and the entries 64 to 127 of its sprite table. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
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

/* 0x02253B94 */
Ov03CellScreen *MemCell;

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
void DWCi_CELLlInit(void)
{
    s32 i;

    MemCell = DWCi_HEAPlAllocEx(sizeof(Ov03CellScreen) * 2, 4);
    for (i = 0; i < 2; i++) {
        MemCell[i].unused = DWCi_QUElFormEx(CELLS, MemCell[i].cells, sizeof(Ov03Cell));
        MemCell[i].used = DWCi_LSTlForm();
        MemCell[i].head.oam = DWCi_OBJlGetOam(i, FIRST_ENTRY);
        MemCell[i].tail.oam = DWCi_OBJlGetOam(i, LAST_ENTRY) + 1;
        DWCi_LSTlPushFront(MemCell[i].used, &MemCell[i].head);
        DWCi_LSTlPushBack(MemCell[i].used, &MemCell[i].tail);
    }
}

/* 0x0224A82C DWCi_CELLlEnd */
void DWCi_CELLlEnd(void)
{
    s32 i;

    for (i = 0; i < 2; i++) {
        DWCi_LSTlDelete(MemCell[i].used);
        DWCi_QUElDelete(MemCell[i].unused);
    }
    DWCi_HEAPlFree_(&MemCell);
}

/* 0x0224A6B8 DWCi_CELLlForm (public code, no C of ours): the first gap that is large enough, from the front or from the back */
Ov03Cell *DWCi_CELLlForm(s32 screen, s32 count, s32 fromFront)
{
    Ov03Cell *cell = DWCi_QUElPopBack(MemCell[screen].unused);
    Ov03Cell *position;
    u32 irq = OS_DisableIrqMask(IRQ_VBLANK);

    if (fromFront) {
        position = &MemCell[screen].head;
        while (position != &MemCell[screen].tail) {
            Ov03Cell *next = position->next;
            Ov03Oam *end = position->oam + position->count;

            if (end + count <= next->oam) {
                cell->oam = end;
                DWCi_LSTlInsert(next, cell);
                break;
            }
            position = next;
        }
        if (position == &MemCell[screen].tail) {
            OS_Terminate();
        }
    } else {
        position = &MemCell[screen].tail;
        while (position != &MemCell[screen].head) {
            Ov03Cell *prev = position->prev;
            Ov03Oam *start = position->oam - count;

            if (start >= prev->oam + prev->count) {
                cell->oam = start;
                DWCi_LSTlInsert(position, cell);
                break;
            }
            position = prev;
        }
        if (position == &MemCell[screen].head) {
            OS_Terminate();
        }
    }
    OS_EnableIrqMask(irq);
    cell->count = count;
    return cell;
}

/* 0x0224A62C DWCi_CELLlDelete */
void DWCi_CELLlDelete(Ov03Cell *cell)
{
    Ov03Oam *oam = cell->oam;
    s32 screen = 0;
    s32 i;

    for (i = 0; i < cell->count; i++, oam++) {
        SetObjEffect(oam, EFFECT_HIDDEN, 0);
    }
    DWCi_LSTlErase(cell);
    if (cell >= MemCell[1].cells) {
        screen = 1;
    }
    DWCi_QUElPushBack(MemCell[screen].unused, cell);
}

/* 0x0224A620 DWCi_CELLlGetObj */
Ov03Oam *DWCi_CELLlGetObj(Ov03Cell *cell, s32 index)
{
    return &cell->oam[index];
}

/* 0x0224A618 DWCi_CELLlGetObjNum */
s32 DWCi_CELLlGetObjNum(Ov03Cell *cell)
{
    return cell->count;
}

/* 0x0224A560 DWCi_CELLlSetEffect */
void DWCi_CELLlSetEffect(Ov03Cell *cell, s32 index, s32 effect, s32 rsParam)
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
void DWCi_CELLlSetPalette(Ov03Cell *cell, s32 index, s32 mode, s32 cParam)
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
void DWCi_CELLlSetPosition(Ov03Cell *cell, s32 index, s32 x, s32 y)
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
void DWCi_CELLlSetPriority(Ov03Cell *cell, s32 index, s32 priority)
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
void DWCi_CELLlGetPosition(Ov03Cell *cell, s32 index, s32 *x, s32 *y)
{
    Ov03GetObjPosition(&cell->oam[index], (u32 *)x, (u32 *)y);
}
