#include "types.h"
#include "arm9_cb.h"

typedef struct {
    s32 w0;
    s32 w4;
} Ent020E98FC;

typedef struct {
    u8 pad0[0x44];
    s32 w44;
    s32 w48;
    u8 pad4c[8];
    Ent020E98FC *p54;
    s32 w58;
    u8 pad5c[4];
    s16 h60;
    u8 pad62[4];
    u16 h66;
} O020E98FC;

extern s32 g_arm9_02134BDC;
extern s32 sub_020ccba0(s32);
extern s32 sub_020cccd4(s32);
extern void func_02286030(s32);
extern s32 sub_020edc44(void);
extern void sub_020edc5c(u16);

void func_arm9_020E98FC(O020E98FC *o)
{
    s32 c = 0;
    s32 v;

    if (sub_020ccba0(1) == 1) {
        return;
    }
    if (sub_020ccba0(c) == 1) {
        return;
    }
    if (sub_020cccd4(7) != 0) {
        o->w44 = 10;
    } else if (o->w44 > 0) {
        o->w44 = o->w44 - 1;
    }
    if (o->w44 <= 0) {
        if (o->w58 == 0) {
            v = 0;
        } else {
            v = o->p54[o->h60].w0;
        }
        if (o->w48 != v) {
            o->w48 = v;
            c = 1;
        }
    }
    if (g_arm9_02134BDC != 0 && c == 1) {
        func_02286030(o->w48);
    }
    if (sub_020edc44() == 0) {
        return;
    }
    if (o->w44 >= 6) {
        return;
    }
    sub_020edc5c(o->h66);
}
