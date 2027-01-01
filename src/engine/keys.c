/* arm9 0x02080818-0x02080B0C, 12 functions: the keys. Compiler flag: -ipa file.
 * A file of its own: its variables are reached from 0x0218EA20, those of the heaps from 0x0218EA0C.
 * All answers are the bits KEY_.... */
#include "types.h"
#include "shared/common.h"
#include "shared/engine.h"
#include "shared/nitro_sdk.h"

/* the hardware's register for the keys, SDK name */
enum {
    REG_KEYINPUT_ADDR = 0x04000130
};

/* lengths in frames */
enum {
    HOLD_FRAMES = 16,           /* a key that is down so long begins to repeat */
    LONG_HOLD_FRAMES = 60,      /* counted from there on */
    REPEAT_FRAMES = 4,
    DOUBLE_PRESS_FRAMES = 20
};

/* KeyState.doublePressState */
enum {
    DOUBLE_PRESS_WAIT_FIRST = 0,
    DOUBLE_PRESS_WAIT_SECOND = 1,
    DOUBLE_PRESS_FOUND = 2
};

/* State of one key reader. The touch screen has the same fields (TouchState in engine.h) */
typedef struct KeyState {
    u16 held;               /* 0x00 */
    u16 pressed;            /* 0x02: down now, up in the frame before */
    u16 released;           /* 0x04: up now, down in the frame before */
    u16 fastRepeat;         /* 0x06: pressed now, or held for 16 frames and then every frame */
    u16 longHeld;           /* 0x08: held for 16 + 60 frames; no function gives it out */
    u16 repeat;             /* 0x0a: pressed now, or held for 16 frames and then every fourth frame */
    u16 doublePress;        /* 0x0c: the same keys pressed again within 20 frames */
    u16 prevHeld;           /* 0x0e */
    s32 holdFrames;         /* 0x10: up to 16 */
    s32 longHoldFrames;     /* 0x14: up to 60, counts when holdFrames is full */
    s32 repeatFrames;       /* 0x18: 0 to 3, the same */
    s32 doublePressFrames;  /* 0x1c: since the first press */
    s32 doublePressState;   /* 0x20: DOUBLE_PRESS_... */
    u16 doublePressKeys;    /* 0x24: keys of the first press */
} KeyState;

/* 0x0218EA20 keys that the game shall not see; nothing in the ROM sets it */
static u16 sKeyMask;
/* 0x0218EA24 1 = sKeys stands still */
static s32 sKeysDisabled;
/* 0x0218EA28 what the game asks for */
static KeyState sKeys;
/* 0x0218EA50 all keys, also while sKeys stands still; nothing asks for them */
static KeyState sRawKeys;

void Keys_Update(KeyState *state, u16 held);
void Keys_ResetRaw(void);

/* The keys that are down. The hardware's register and the ARM7's copy of X and Y both have a 0 for a key that is down */
static inline u16 ReadPad(void)
{
    return (u16)(((*(volatile u16 *)REG_KEYINPUT_ADDR | *(volatile u16 *)HW_BUTTON_XY_BUF) ^ KEYS_ALL) & KEYS_ALL);
}

static inline s32 IsLidClosed(void)
{
    return (s32)((*(volatile u16 *)HW_BUTTON_XY_BUF & PAD_DETECT_FOLD_MASK) >> 15);
}

/* 0x02080818 Forgets all keys */
void Keys_Init(void)
{
    Keys_ResetRaw();
    Keys_Reset();
}

/* 0x02080828 The task that reads the keys once per frame; with the lid closed no key is down */
void Keys_Task(void)
{
    u16 held;

    held = ReadPad();
    if (IsLidClosed()) {
        held = 0;
    }
    Keys_Update(&sRawKeys, held);
    if (sKeysDisabled != 0) {
        return;
    }
    Keys_Update(&sKeys, (u16)(held & ~sKeyMask));
}

/* 0x020808B8 Works out one reader's fields from the keys that are down now */
void Keys_Update(KeyState *state, u16 held)
{
    state->prevHeld = state->held;
    state->held = held;
    state->pressed = (u16)(~state->prevHeld & state->held);
    state->released = (u16)(~state->held & state->prevHeld);

    if (state->held != state->prevHeld) {
        state->holdFrames = 0;
    } else if (state->holdFrames < HOLD_FRAMES) {
        state->holdFrames++;
    }
    state->fastRepeat = (u16)((state->holdFrames >= HOLD_FRAMES) ? state->held : state->pressed);

    if (state->held != state->prevHeld) {
        state->longHoldFrames = 0;
    } else if (state->holdFrames >= HOLD_FRAMES) {
        if (state->longHoldFrames < LONG_HOLD_FRAMES) {
            state->longHoldFrames++;
        }
    }
    state->longHeld = (u16)((state->longHoldFrames >= LONG_HOLD_FRAMES) ? state->held : 0);

    if (state->held != state->prevHeld) {
        state->repeatFrames = 0;
    } else if (state->holdFrames >= HOLD_FRAMES) {
        state->repeatFrames++;
    }
    state->repeat = (u16)((state->repeatFrames >= REPEAT_FRAMES) ? state->held : state->pressed);
    if (state->repeatFrames >= REPEAT_FRAMES) {
        state->repeatFrames = 0;
    }

    switch (state->doublePressState) {
    case DOUBLE_PRESS_WAIT_FIRST:
        if (state->pressed == 0) {
            return;
        }
        state->doublePressKeys = state->pressed;
        state->doublePressFrames = 0;
        state->doublePressState = DOUBLE_PRESS_WAIT_SECOND;
        break;
    case DOUBLE_PRESS_WAIT_SECOND:
        state->doublePressFrames++;
        if (state->doublePressFrames > DOUBLE_PRESS_FRAMES) {
            state->doublePressFrames = 0;
            state->doublePressState = DOUBLE_PRESS_WAIT_FIRST;
        } else if (state->doublePressKeys == state->pressed) {
            state->doublePress = state->doublePressKeys;
            state->doublePressFrames = 0;
            state->doublePressState = DOUBLE_PRESS_FOUND;
        }
        break;
    case DOUBLE_PRESS_FOUND:
        state->doublePress = 0;
        state->doublePressFrames = 0;
        state->doublePressState = DOUBLE_PRESS_WAIT_FIRST;
        break;
    }
}

/* 0x02080A64 Clears the reader of all keys */
void Keys_ResetRaw(void)
{
    MI_CpuFill8(&sRawKeys, 0, sizeof(sRawKeys));
}

/* 0x02080A80 Clears the reader that the game asks; a key that is still down then counts as pressed again */
void Keys_Reset(void)
{
    MI_CpuFill8(&sKeys, 0, sizeof(sKeys));
}

/* 0x02080A9C 1 = the game's keys stand still, 0 = they work again */
void Keys_SetDisabled(s32 disabled)
{
    sKeysDisabled = disabled;
}

/* 0x02080AAC Keys that are down */
u16 Keys_Held(void)
{
    return sKeys.held;
}

/* 0x02080ABC Keys that went down in this frame */
u16 Keys_Pressed(void)
{
    return sKeys.pressed;
}

/* 0x02080ACC Keys that were let go in this frame */
u16 Keys_Released(void)
{
    return sKeys.released;
}

/* 0x02080ADC As Keys_Pressed, and again in every frame when a key is held for 16 frames */
u16 Keys_FastRepeated(void)
{
    return sKeys.fastRepeat;
}

/* 0x02080AEC As Keys_Pressed, and again in every fourth frame when a key is held for 16 frames: for cursors */
u16 Keys_Repeated(void)
{
    return sKeys.repeat;
}

/* 0x02080AFC Keys that were pressed twice within 20 frames */
u16 Keys_DoublePressed(void)
{
    return sKeys.doublePress;
}
