/* ov03_022434bc: the scroll bar of the Wi-Fi setup screen (scrollbar.c of Nintendo's DWC utility). Our own C, but for one function:
 * Public code: pokebw2, lib/dwcutilui/src/scrollbar.c for 0x0224389C, with our names. The order of the two tables is also from there.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

/* the parts that a touch can be on */
enum { PART_NONE, PART_HANDLE, PART_UP, PART_DOWN, PART_BAR };

/* what the bar is doing; PART_UP and PART_DOWN: that arrow is held */
enum { STATE_IDLE, STATE_DRAGGING };

typedef struct {
    Ov03Cell *handle;
    u8 unk04[8];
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

const u8 data_022500B0[3] = { 85, 54, 30 }; /* the length of the handle of each kind */
const u8 data_022500AC[3] = { 0x10, 0x0f, 0x0e }; /* and its cell */

Ov03Scrollbar *data_02253B48;

void func_ov03_022434BC(s32 position);
void func_ov03_022434F8(s32 part, Ov03Rect *rect);
s32 func_ov03_022435D8(s32 part);
s32 func_ov03_02243624(void);
void func_ov03_022436B0(void);
void func_ov03_02243724(s32 part);
void func_ov03_02243750(s32 position);
void func_ov03_022437CC(void);
void func_ov03_0224389C(Ov03Task *task, void *arg);

/* 0x02243AFC DWCi_SBlInit */
void func_ov03_02243AFC(s32 kind, s32 range, u16 x, u16 y, s32 position)
{
    data_02253B48 = func_ov03_0224BB24(sizeof(Ov03Scrollbar), 4);
    data_02253B48->kind = kind;
    data_02253B48->range = range;
    data_02253B48->position = position;
    func_ov03_0224B704(x, y, &data_02253B48->origin);
    data_02253B48->handle = func_ov03_0224A950(0, data_022500AC[kind], 1);
    func_ov03_0224A3CC(data_02253B48->handle, -1, x, y + position);
    func_ov03_0224A358(data_02253B48->handle, -1, 1);
    data_02253B48->task = func_ov03_0224CD08(0, func_ov03_0224389C, 0, 0x80);
}

/* 0x02243ABC DWCi_SBlEnd */
void func_ov03_02243ABC(void)
{
    func_ov03_0224CC48(0, data_02253B48->task);
    func_ov03_0224A62C(data_02253B48->handle);
    func_ov03_0224BAD4(&data_02253B48);
}

/* 0x02243AA8 DWCi_SBlGet */
u8 func_ov03_02243AA8(void)
{
    return data_02253B48->position;
}

/* 0x02243A94 DWCi_SBlGetState */
u8 func_ov03_02243A94(void)
{
    return data_02253B48->event;
}

/* 0x02243A88 DWCi_SBlSet */
void func_ov03_02243A88(s32 position)
{
    func_ov03_022434BC(position);
}

/* 0x02243A70 DWCi_SBlEnable */
void func_ov03_02243A70(void)
{
    data_02253B48->locked = FALSE;
}

/* 0x02243A58 DWCi_SBlDisable */
void func_ov03_02243A58(void)
{
    data_02253B48->locked = TRUE;
}

/* 0x0224389C taskMain (public code) */
void func_ov03_0224389C(Ov03Task *task, void *arg)
{
    data_02253B48->event = OV03_SCROLL_NONE;
    switch (data_02253B48->state) {
    case STATE_IDLE:
        if (data_02253B48->locked) {
            break;
        }
        switch (func_ov03_02243624()) {
        case PART_HANDLE:
            if (data_02253B48->kind != 0) {
                func_ov03_02244D90(0x16);
                func_ov03_02244D70(0);
                data_02253B48->event = OV03_SCROLL_GRAB;
                func_ov03_0224BC90(&data_02253B48->grabPoint);
                data_02253B48->grabPosition = data_02253B48->position;
                data_02253B48->state = STATE_DRAGGING;
            }
            break;
        case PART_UP:
            func_ov03_02243724(PART_UP);
            break;
        case PART_DOWN:
            func_ov03_02243724(PART_DOWN);
            break;
        case PART_BAR:
            func_ov03_022436B0();
            break;
        }
        break;
    case STATE_DRAGGING:
        func_ov03_022437CC();
        break;
    case PART_UP:
        if (func_ov03_022435D8(PART_UP) != PART_UP) {
            data_02253B48->event = OV03_SCROLL_UP_END;
            data_02253B48->state = STATE_IDLE;
        } else if (func_ov03_02243624() == PART_UP) {
            func_ov03_02243724(PART_UP);
        }
        break;
    case PART_DOWN:
        if (func_ov03_022435D8(PART_DOWN) != PART_DOWN) {
            data_02253B48->event = OV03_SCROLL_DOWN_END;
            data_02253B48->state = STATE_IDLE;
        } else if (func_ov03_02243624() == PART_DOWN) {
            func_ov03_02243724(PART_DOWN);
        }
        break;
    }
}

/* 0x022437CC moveBar: the handle follows the pen while it is near the bar */
void func_ov03_022437CC(void)
{
    Ov03Point point;
    s32 position;
    s32 max;

    if (func_ov03_0224BE64(&data_0225027C)) {
        func_ov03_0224BC90(&point);
        if (point.x >= data_02253B48->origin.x - 30) {
            position = data_02253B48->grabPosition + (point.y - data_02253B48->grabPoint.y);
            if (position < 0) {
                position = 0;
            } else {
                max = data_02253B48->range - data_022500B0[data_02253B48->kind];
                if (position >= max) {
                    position = max;
                }
            }
            func_ov03_02243750(position);
            func_ov03_022434BC(position);
            data_02253B48->event = OV03_SCROLL_DRAG;
            return;
        }
    }
    func_ov03_02244D2C();
    data_02253B48->state = STATE_IDLE;
    data_02253B48->event = OV03_SCROLL_RELEASE;
}

/* 0x02243750 playSound: louder and higher the farther the handle moves in a frame */
void func_ov03_02243750(s32 position)
{
    s32 distance = data_02253B48->position - position;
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
        volume = sub_02000d98(0x7f, 6 - distance);
    }
    func_ov03_02244D70(volume);
    if (distance < 2) {
        pitch = -0x100;
    } else if (distance >= 6) {
        pitch = 0x100;
    } else {
        pitch = sub_02000d98(0x200, 6 - distance) - 0x100;
    }
    func_ov03_02244D4C(0xffff, pitch);
}

/* 0x02243724 stepBar: an arrow is held */
void func_ov03_02243724(s32 part)
{
    data_02253B48->state = part;
    data_02253B48->event = (part == PART_UP) ? OV03_SCROLL_UP : OV03_SCROLL_DOWN;
}

/* 0x022436B0 setBar: the handle's middle jumps to the pen */
void func_ov03_022436B0(void)
{
    Ov03Point point;
    u8 length;
    s32 position;
    s32 max;

    func_ov03_0224BC90(&point);
    length = data_022500B0[data_02253B48->kind];
    position = point.y - data_02253B48->origin.y - length / 2;
    if (position < 0) {
        position = 0;
    } else {
        max = data_02253B48->range - length;
        if (position >= max) {
            position = max;
        }
    }
    func_ov03_022434BC(position);
    data_02253B48->event = OV03_SCROLL_RELEASE;
}

/* 0x02243624 isTrigger: the part that the pen went down on */
s32 func_ov03_02243624(void)
{
    Ov03Rect rect;
    s32 part;

    func_ov03_022434F8(PART_HANDLE, &rect);
    if (func_ov03_0224BD8C(&rect)) {
        return PART_HANDLE;
    }
    for (part = PART_UP; part <= PART_DOWN; part++) {
        func_ov03_022434F8(part, &rect);
        if (func_ov03_0224BD8C(&rect)) {
            return part;
        }
    }
    func_ov03_022434F8(PART_BAR, &rect);
    return func_ov03_0224BDF8(&rect) ? PART_BAR : PART_NONE;
}

/* 0x022435D8 isTouch: the arrow that the pen is on, either of them whichever is asked for */
s32 func_ov03_022435D8(s32 part)
{
    Ov03Rect rect;
    s32 i;

    for (i = PART_UP; i <= PART_DOWN; i++) {
        func_ov03_022434F8(i, &rect);
        if (func_ov03_0224BE64(&rect)) {
            return i;
        }
    }
    return PART_NONE;
}

/* 0x022434F8 calcRect */
void func_ov03_022434F8(s32 part, Ov03Rect *rect)
{
    rect->left = data_02253B48->origin.x;
    rect->right = rect->left + 12;
    switch (part) {
    case PART_NONE:
        break;
    case PART_HANDLE:
        rect->top = data_02253B48->origin.y + data_02253B48->position;
        rect->bottom = rect->top + data_022500B0[data_02253B48->kind];
        break;
    case PART_UP:
        rect->top = data_02253B48->origin.y - 13;
        rect->bottom = data_02253B48->origin.y;
        break;
    case PART_DOWN:
        rect->top = data_02253B48->origin.y + data_02253B48->range;
        rect->bottom = rect->top + 13;
        break;
    case PART_BAR:
        rect->top = data_02253B48->origin.y;
        rect->bottom = rect->top + data_02253B48->range;
        break;
    default:
        break;
    }
}

/* 0x022434BC disp */
void func_ov03_022434BC(s32 position)
{
    func_ov03_0224A3CC(data_02253B48->handle, -1, data_02253B48->origin.x, position + data_02253B48->origin.y);
    data_02253B48->position = position;
}
