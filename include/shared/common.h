/* Small things that every part of the game uses: keys, the size of the screens, rectangles, fixed-point numbers. */
#ifndef SHARED_COMMON_H
#define SHARED_COMMON_H
#include "types.h"

/* ---- constants ---- */

/* Answers of Keys_Held, Keys_Pressed, Keys_Repeated and the others: one bit per button, as the hardware has them */
enum {
    KEY_A = 1,
    KEY_B = 2,
    KEY_SELECT = 4,
    KEY_START = 8,
    KEY_RIGHT = 0x10,
    KEY_LEFT = 0x20,
    KEY_UP = 0x40,
    KEY_DOWN = 0x80,
    KEY_R = 0x100,
    KEY_L = 0x200,
    KEY_X = 0x400,
    KEY_Y = 0x800,

    KEYS_UP_DOWN = 0xc0,
    KEYS_LEFT_RIGHT = 0x30,
    KEYS_ALL_DIRECTIONS = 0xf0,
    KEYS_RESET = 0x30c,         /* L, R, START and SELECT: NitroMain starts the game again */
    KEY_DEBUG = 0x2000,         /* the debug button of the development hardware: shows that the friend list is full */
    KEYS_ALL = 0x2fff           /* what Keys_Task reads */
};

/* Two bytes that tell of the touch areas, high the tapped one, low the one that is held: what each is without a touch */
enum {
    TOUCH_NONE = 0xff
};

/* "None" and "nowhere" */
enum {
    NO_WINDOW = 0xff,
    NO_THREAD = 0xff,               /* thread of a script */
    NEW_SPRITE = 0xffff,            /* last parameter of the functions that make an icon: make a sprite instead of changing one */
    OFF_SCREEN = 999                /* x and y of a sprite or window that nobody shall see */
};

/* First parameter of the functions that choose between the two screens (Screen_FadeIn, Sprite_Create, Character_Create, Map_ScrollTo and
 * their neighbours). Any other number than 0 is the main screen. SpriteGroup_Create has it the other way round. */
enum {
    SCREEN_SUB = 0,
    SCREEN_MAIN = 1
};

/* One screen in pixels, and in tiles of 8 x 8 pixels */
enum {
    SCREEN_WIDTH = 256,
    SCREEN_HEIGHT = 192,
    SCREEN_TILES_X = 32,
    SCREEN_TILES_Y = 24
};

/* ---- types ---- */

/* Rectangle by value, all signed */
typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

/* Four halfwords that are not such a rectangle or not known to be one: rows of tables, touch areas (left, top, right, bottom) */
typedef struct Quad16 {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Quad16;

/* One fixed-point number by value */
typedef struct Fx32 {
    s32 v;
} Fx32;

/* A box by value, in tiles */
typedef struct Box8 {
    u8 x;
    u8 y;
    u8 w;
    u8 h;
} Box8;

/* Fixed-point number whose integer half is also read and written alone */
typedef union Split32 {
    s32 w;
    struct {
        u16 lo;
        s16 hi;
    } h;
} Split32;

#endif
