/* arm9 0x02077480-0x02077924, 10 functions: eight scroll bars run as tasks.
 * A bar has a value from 0 to maxValue (in the lists of ov07 and ov11: the first visible row). Its knob is a sprite of the main
 * screen that the caller makes. A bar is named by the id of its task. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/engine.h"
#include "shared/sprites.h"
#include "shared/windows.h"

enum {
    MAX_SCROLL_BARS = 8,
    NO_SCROLL_BAR = -1          /* in gScrollBarIds: the place is free */
};

/* ScrollBar.state */
enum {
    SCROLL_BAR_RUNS = 0,
    SCROLL_BAR_HIDDEN = 1,
    SCROLL_BAR_SHOWN_AGAIN = 2  /* runs from the next frame on */
};

/* the knob of a bar: the record of Sprite_GetMain (Sprite in sprites.c), only what this file uses */
typedef struct {
    u8 pad0[2];
    s16 x;
    u8 pad4[2];
    s16 y;
    u8 pad8[0x12];
    u16 flags;                  /* SPRITE_... */
} Knob;

/* the task of one bar. Places in pixels. */
typedef struct ScrollBar {
    u8 pad0[0x10];
    void (*onEnd)(void);
    u8 pad14[8];
    s32 id;                     /* 0x1c: of the task */
    u16 state;                  /* 0x20: SCROLL_BAR_... */
    s16 unusedA;                /* 0x22: only set to 0, not used */
    s16 unusedB;                /* 0x24: the same */
    s16 value;                  /* 0x26 */
    s16 maxValue;               /* 0x28 */
    s16 left;                   /* 0x2a: the area the stylus can touch */
    s16 top;                    /* 0x2c */
    s16 right;                  /* 0x2e */
    s16 bottom;                 /* 0x30 */
    s16 width;                  /* 0x32 */
    s16 height;                 /* 0x34 */
    u8 canGoBack;               /* 0x36: set when value > maxValue, which never happens, and never read */
    u8 canGoOn;                 /* 0x37: 1 when the bar starts below its largest value, never read */
    Knob *knob;                 /* 0x38 */
    s16 knobOffsetX;            /* 0x3c */
    s16 knobOffsetY;            /* 0x3e */
    void (*callback)(struct ScrollBar *);   /* 0x40: called every frame, may be 0 */
    u8 unusedC;                 /* 0x44: only set to 0, not used */
    u8 touchedOutside;          /* 0x45: 1 = the touch began beside the bar and does not count */
} ScrollBar;

/* 0x02181C18 task ids of the bars */
s32 gScrollBarIds[MAX_SCROLL_BARS];

void ScrollBar_Task(void);
void ScrollBar_Update(ScrollBar *bar, s32 touchX, s32 touchY);
ScrollBar *ScrollBar_Find(s32 id);

/* 0x02077480 marks the eight places as free */
void ScrollBar_InitAll(void)
{
    s32 i;

    for (i = 0; i < MAX_SCROLL_BARS; i++) {
        gScrollBarIds[i] = NO_SCROLL_BAR;
    }
}

/* 0x020774A4 makes a bar from a ScrollBarSetup and returns its id, -1 when all places are taken. callback: address of a function
 * that is called every frame, or 0. */
s32 ScrollBar_Create(s32 callback, void *settings)
{
    ScrollBarSetup *setup = settings;
    ScrollBar *bar;
    s32 *place;
    s32 i;
    s16 maxValue;
    s16 value;
    s32 percent;

    place = 0;
    for (i = 0; i < MAX_SCROLL_BARS; i++) {
        if (gScrollBarIds[i] == NO_SCROLL_BAR) {
            place = &gScrollBarIds[i];
            break;
        }
    }
    if (place == 0) {
        return NO_SCROLL_BAR;
    }
    bar = Task_Create(ScrollBar_Task, 0x11f);
    bar->onEnd = 0;
    bar->id = Task_GetId(bar);
    *place = bar->id;
    bar->state = SCROLL_BAR_RUNS;
    bar->unusedA = 0;
    bar->unusedB = 0;
    maxValue = setup->count - setup->visible;
    if (maxValue < 0) {
        maxValue = 0;
    }
    bar->maxValue = maxValue;
    value = setup->value;
    if (value > maxValue) {
        value = maxValue;
    } else if (value < 0) {
        value = 0;
    }
    bar->value = value;
    bar->left = setup->x;
    bar->top = setup->y;
    bar->right = setup->x + setup->width;
    bar->bottom = setup->y + setup->height;
    bar->width = setup->width;
    bar->height = setup->height;
    bar->canGoBack = 0;
    bar->canGoOn = 0;
    if (bar->value > bar->maxValue) {
        bar->canGoBack = 1;
    }
    if (bar->value < bar->maxValue) {
        bar->canGoOn = 1;
    }
    bar->knob = Sprite_GetMain(setup->knobSprite);
    bar->knob->x = bar->left + setup->knobOffsetX;
    percent = bar->value * 100 / bar->maxValue;
    bar->knob->y = setup->knobOffsetY + (bar->top + bar->height * percent / 100);
    bar->knobOffsetX = setup->knobOffsetX;
    bar->knobOffsetY = setup->knobOffsetY;
    bar->callback = (void (*)(ScrollBar *))callback;
    bar->unusedC = 0;
    return *place;
}

/* 0x0207765C ends the bar's task and frees its place; the knob sprite stays */
void ScrollBar_Delete(s32 id)
{
    s32 i;

    if (id == NO_SCROLL_BAR) {
        return;
    }
    for (i = 0; i < MAX_SCROLL_BARS; i++) {
        if (id == gScrollBarIds[i]) {
            Task_EndById(id);
            gScrollBarIds[i] = NO_SCROLL_BAR;
            return;
        }
    }
}

/* 0x020776A8 the task of a bar: callback and ScrollBar_Update, unless it is hidden. Without a touch the point is -1, -1. */
void ScrollBar_Task(void)
{
    ScrollBar *bar = Task_GetCurrent();
    s32 touchX = -1;
    s32 touchY = -1;

    if (Touch_IsHeld() != 0) {
        touchX = (s16)Touch_GetX();
        touchY = (s16)Touch_GetY();
    }
    switch (bar->state) {
    case SCROLL_BAR_RUNS:
        break;
    case SCROLL_BAR_HIDDEN:
        return;
    case SCROLL_BAR_SHOWN_AGAIN:
        bar->state = SCROLL_BAR_RUNS;
        break;
    default:
        return;
    }
    if (bar->callback != 0) {
        bar->callback(bar);
    }
    ScrollBar_Update(bar, touchX, touchY);
}

/* 0x0207772C puts the knob where the value is. While the stylus holds the bar, the knob follows it and the value is chosen from its
 * height; a touch that began beside the bar does not count until it is let go. */
void ScrollBar_Update(ScrollBar *bar, s32 touchX, s32 touchY)
{
    s32 i;
    s32 limit;
    s32 inside = 0;
    s32 values;
    s16 permille;

    bar->knob->y = bar->knobOffsetY + (bar->top + (bar->value * bar->height) / bar->maxValue);
    if (Touch_IsReleased() != 0) {
        bar->touchedOutside = 0;
    }
    if (bar->left <= touchX && bar->right >= touchX && bar->top <= touchY && bar->bottom >= touchY) {
        inside = 1;
    }
    if (inside == 0) {
        if (Touch_IsPressed() != 0) {
            bar->touchedOutside = 1;
        }
        return;
    }
    if (bar->touchedOutside == 1) {
        return;
    }
    permille = ((s16)(touchY - bar->top) * 1000) / bar->height;
    bar->knob->y = touchY + bar->knobOffsetY;
    if (permille == 1000) {
        bar->value = bar->maxValue;
        return;
    }
    values = bar->maxValue + 1;
    /* do/while: the ROM sets limit only behind the first test of values */
    i = 0;
    if (values <= 0) {
        return;
    }
    limit = 0;
    do {
        if (permille <= limit / values) {
            bar->value = i;
            return;
        }
        i++;
        limit += 1000;
    } while (i < values);
}

/* 0x02077854 stops a bar and hides its knob */
void ScrollBar_Hide(s32 id)
{
    ScrollBar *bar = ScrollBar_Find(id);

    if (bar != 0) {
        bar->state = SCROLL_BAR_HIDDEN;
        bar->knob->flags |= SPRITE_HIDDEN;
    }
}

/* 0x02077880 lets a bar go on and shows its knob */
void ScrollBar_Show(s32 id)
{
    ScrollBar *bar = ScrollBar_Find(id);

    if (bar != 0) {
        bar->state = SCROLL_BAR_SHOWN_AGAIN;
        bar->knob->flags &= ~SPRITE_HIDDEN;
    }
}

/* 0x020778AC the value of a bar, 0 when there is no such bar */
s32 ScrollBar_GetValue(s32 id)
{
    ScrollBar *bar = ScrollBar_Find(id);

    if (bar != 0) {
        return bar->value;
    }
    return 0;
}

/* 0x020778C4 sets the value; the caller keeps it within the limits */
void ScrollBar_SetValue(s32 id, s32 value)
{
    ScrollBar *bar = ScrollBar_Find(id);

    if (bar != 0) {
        bar->value = value;
    }
}

/* 0x020778DC the task of a bar, 0 when no bar has this id */
ScrollBar *ScrollBar_Find(s32 id)
{
    s32 i;

    if (id == NO_SCROLL_BAR) {
        return 0;
    }
    for (i = 0; i < MAX_SCROLL_BARS; i++) {
        if (id == gScrollBarIds[i]) {
            return Task_GetById(id);
        }
    }
    return 0;
}
