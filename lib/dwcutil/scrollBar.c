/* scrollBar.c (ov03, 0x022434BC): the scroll bar of the Wi-Fi setup screen (scrollbar.c of Nintendo's DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scrollbar.c for 0x0224389C, with our names. The order of the two tables is also from there.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* the parts that a touch can be on */
enum { PART_NONE, PART_HANDLE, PART_UP, PART_DOWN, PART_BAR };

/* what the bar is doing; PART_UP and PART_DOWN: that arrow is held */
enum { STATE_IDLE, STATE_DRAGGING };

typedef struct {
    Ov03Cell *handle;
    u8 pad4[8];
    Ov03Task *task; /* 0x0c */
    Ov03Point origin; /* 0x10: the top of the bar */
    Ov03Point grabPoint; /* 0x14 */
    u8 grabPosition; /* 0x18: where the handle was when it was touched */
    u8 range; /* 0x19 */
    u8 position; /* 0x1a */
    u8 kind; /* 0x1b */
    u8 state; /* 0x1c */
    u8 event; /* 0x1d: OV03_SCROLL_... */
    u8 locked; /* 0x1e */
} Ov03Scrollbar;

/* 0x022500B0 */
const u8 scrollbar_BAR_LENGTH[3] = { 85, 54, 30 }; /* the length of the handle of each kind */
/* 0x022500AC */
const u8 CELL_BAR[3] = { 0x10, 0x0f, 0x0e }; /* and its cell */

/* 0x02253B48 */
Ov03Scrollbar *MemSb;

void scrollbar_disp(s32 position);
void calcRect(s32 part, Ov03Rect *rect);
s32 isTouch(s32 part);
s32 isTrigger(void);
void setBar(void);
void stepBar(s32 part);
void playSound(s32 position);
void moveBar(void);
void scrollbar_taskMain(Ov03Task *task, void *arg);

/* 0x02243AFC DWCi_SBlInit */
void DWCi_SBlInit(s32 kind, s32 range, u16 x, u16 y, s32 position)
{
    MemSb = DWCi_HEAPlAllocEx(sizeof(Ov03Scrollbar), 4);
    MemSb->kind = kind;
    MemSb->range = range;
    MemSb->position = position;
    DWCi_InputCoord(x, y, &MemSb->origin);
    MemSb->handle = DWCi_CEINlSetExCell(0, CELL_BAR[kind], 1);
    DWCi_CELLlSetPosition(MemSb->handle, -1, x, y + position);
    DWCi_CELLlSetPriority(MemSb->handle, -1, 1);
    MemSb->task = DWCi_TSKlForm(0, scrollbar_taskMain, 0, 0x80);
}

/* 0x02243ABC DWCi_SBlEnd */
void DWCi_SBlEnd(void)
{
    DWCi_TSKlDeleteEx(0, MemSb->task);
    DWCi_CELLlDelete(MemSb->handle);
    DWCi_HEAPlFree_(&MemSb);
}

/* 0x02243AA8 DWCi_SBlGet */
u8 DWCi_SBlGet(void)
{
    return MemSb->position;
}

/* 0x02243A94 DWCi_SBlGetState */
u8 DWCi_SBlGetState(void)
{
    return MemSb->event;
}

/* 0x02243A88 DWCi_SBlSet */
void DWCi_SBlSet(s32 position)
{
    scrollbar_disp(position);
}

/* 0x02243A70 DWCi_SBlEnable */
void DWCi_SBlEnable(void)
{
    MemSb->locked = FALSE;
}

/* 0x02243A58 DWCi_SBlDisable */
void DWCi_SBlDisable(void)
{
    MemSb->locked = TRUE;
}

/* 0x0224389C taskMain (public code) */
void scrollbar_taskMain(Ov03Task *task, void *arg)
{
    MemSb->event = OV03_SCROLL_NONE;
    switch (MemSb->state) {
    case STATE_IDLE:
        if (MemSb->locked) {
            break;
        }
        switch (isTrigger()) {
        case PART_HANDLE:
            if (MemSb->kind != 0) {
                DWCi_SNDlPlay(0x16);
                DWCi_SNDlSetVolume(0);
                MemSb->event = OV03_SCROLL_GRAB;
                DWCi_TPlGet(&MemSb->grabPoint);
                MemSb->grabPosition = MemSb->position;
                MemSb->state = STATE_DRAGGING;
            }
            break;
        case PART_UP:
            stepBar(PART_UP);
            break;
        case PART_DOWN:
            stepBar(PART_DOWN);
            break;
        case PART_BAR:
            setBar();
            break;
        }
        break;
    case STATE_DRAGGING:
        moveBar();
        break;
    case PART_UP:
        if (isTouch(PART_UP) != PART_UP) {
            MemSb->event = OV03_SCROLL_UP_END;
            MemSb->state = STATE_IDLE;
        } else if (isTrigger() == PART_UP) {
            stepBar(PART_UP);
        }
        break;
    case PART_DOWN:
        if (isTouch(PART_DOWN) != PART_DOWN) {
            MemSb->event = OV03_SCROLL_DOWN_END;
            MemSb->state = STATE_IDLE;
        } else if (isTrigger() == PART_DOWN) {
            stepBar(PART_DOWN);
        }
        break;
    }
}

/* 0x022437CC moveBar: the handle follows the pen while it is near the bar */
void moveBar(void)
{
    Ov03Point point;
    s32 position;
    s32 max;

    if (DWCi_TPlCheck(&DWCi_R_SCR)) {
        DWCi_TPlGet(&point);
        if (point.x >= MemSb->origin.x - 30) {
            position = MemSb->grabPosition + (point.y - MemSb->grabPoint.y);
            if (position < 0) {
                position = 0;
            } else {
                max = MemSb->range - scrollbar_BAR_LENGTH[MemSb->kind];
                if (position >= max) {
                    position = max;
                }
            }
            playSound(position);
            scrollbar_disp(position);
            MemSb->event = OV03_SCROLL_DRAG;
            return;
        }
    }
    DWCi_SNDlStop();
    MemSb->state = STATE_IDLE;
    MemSb->event = OV03_SCROLL_RELEASE;
}

/* 0x02243750 playSound: louder and higher the farther the handle moves in a frame */
void playSound(s32 position)
{
    s32 distance = MemSb->position - position;
    s32 volume;
    s32 pitch;

    if (distance < 0) {
        distance = -distance;
    }
    if (distance < 2) {
        volume = 0;
    } else if (distance >= 6) {
        volume = 0x7f;
    } else {
        volume = FX_DivS32(0x7f, 6 - distance);
    }
    DWCi_SNDlSetVolume(volume);
    if (distance < 2) {
        pitch = -0x100;
    } else if (distance >= 6) {
        pitch = 0x100;
    } else {
        pitch = FX_DivS32(0x200, 6 - distance) - 0x100;
    }
    DWCi_SNDlSetPitch(0xffff, pitch);
}

/* 0x02243724 stepBar: an arrow is held */
void stepBar(s32 part)
{
    MemSb->state = part;
    MemSb->event = (part == PART_UP) ? OV03_SCROLL_UP : OV03_SCROLL_DOWN;
}

/* 0x022436B0 setBar: the handle's middle jumps to the pen */
void setBar(void)
{
    Ov03Point point;
    u8 length;
    s32 position;
    s32 max;

    DWCi_TPlGet(&point);
    length = scrollbar_BAR_LENGTH[MemSb->kind];
    position = point.y - MemSb->origin.y - length / 2;
    if (position < 0) {
        position = 0;
    } else {
        max = MemSb->range - length;
        if (position >= max) {
            position = max;
        }
    }
    scrollbar_disp(position);
    MemSb->event = OV03_SCROLL_RELEASE;
}

/* 0x02243624 isTrigger: the part that the pen went down on */
s32 isTrigger(void)
{
    Ov03Rect rect;
    s32 part;

    calcRect(PART_HANDLE, &rect);
    if (DWCi_TPlCheckRepeat(&rect)) {
        return PART_HANDLE;
    }
    for (part = PART_UP; part <= PART_DOWN; part++) {
        calcRect(part, &rect);
        if (DWCi_TPlCheckRepeat(&rect)) {
            return part;
        }
    }
    calcRect(PART_BAR, &rect);
    return DWCi_TPlCheckTrigger(&rect) ? PART_BAR : PART_NONE;
}

/* 0x022435D8 isTouch: the arrow that the pen is on, either of them whichever is asked for */
s32 isTouch(s32 part)
{
    Ov03Rect rect;
    s32 i;

    for (i = PART_UP; i <= PART_DOWN; i++) {
        calcRect(i, &rect);
        if (DWCi_TPlCheck(&rect)) {
            return i;
        }
    }
    return PART_NONE;
}

/* 0x022434F8 calcRect */
void calcRect(s32 part, Ov03Rect *rect)
{
    rect->left = MemSb->origin.x;
    rect->right = rect->left + 12;
    switch (part) {
    case PART_NONE:
        break;
    case PART_HANDLE:
        rect->top = MemSb->origin.y + MemSb->position;
        rect->bottom = rect->top + scrollbar_BAR_LENGTH[MemSb->kind];
        break;
    case PART_UP:
        rect->top = MemSb->origin.y - 13;
        rect->bottom = MemSb->origin.y;
        break;
    case PART_DOWN:
        rect->top = MemSb->origin.y + MemSb->range;
        rect->bottom = rect->top + 13;
        break;
    case PART_BAR:
        rect->top = MemSb->origin.y;
        rect->bottom = rect->top + MemSb->range;
        break;
    default:
        break;
    }
}

/* 0x022434BC disp */
void scrollbar_disp(s32 position)
{
    DWCi_CELLlSetPosition(MemSb->handle, -1, MemSb->origin.x, position + MemSb->origin.y);
    MemSb->position = position;
}
