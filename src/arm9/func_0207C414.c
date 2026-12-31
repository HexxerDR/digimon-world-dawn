#include "types.h"

/* A 20.12 fixed-point value passed by value. */
typedef struct {
    s32 v;
} Fx0207C414;

typedef struct {
    u8 pad0[0x3c];
    Fx0207C414 scaleX; /* 0x3C */
    Fx0207C414 scaleY; /* 0x40 */
    u8 pad44[0x14];
} Sprite0207C414;

extern Sprite0207C414 g_arm9_02187770[];

/* Sets the scale of a main screen sprite. */
Sprite0207C414 *func_arm9_0207C414(s32 idx, Fx0207C414 x, Fx0207C414 y)
{
    if (idx < 0 || idx >= 0x83) {
        return 0;
    }
    g_arm9_02187770[idx].scaleX.v = x.v;
    g_arm9_02187770[idx].scaleY.v = y.v;
    return &g_arm9_02187770[idx];
}

