#include "types.h"

typedef struct {
    u16 cur;
    u16 pressed;
    u16 released;
    u16 repeat;
    u16 hold;
    u16 h0a;
    u16 h0c;
    u16 h0e;
    u16 flag;
    u16 prev;
    u16 x;
    u16 y;
    s16 sx;
    s16 sy;
    u16 dist;
    u16 angle;
    u16 lx;
    u16 ly;
    u8 pad24[4];
    s32 cnt28;
    s32 cnt2c;
    s32 cnt30;
    s32 cnt34;
    s32 state38;
    u16 h3c;
    u16 h3e;
    s32 cnt40;
    s32 state44;
    u16 h48;
    u16 h4a;
    s16 h4c;
    s16 h4e;
} Hc2Pad;

#define PI 3.141592653589793

s32 sub_02080ce8(Hc2Pad *);
s32 sub_02080d48(Hc2Pad *);
s32 sub_02082060(s32, s32);      /* brings an angle into 0..359 degrees */
double sub_02025590(double, double); /* atan2 of the C library */
float func_arm9_020287B0(float); /* _fsqrt of the floating point runtime */

/* The float versions in the C library's math header are inline: atan2f calls atan2, sqrtf the runtime's _fsqrt. */
static inline float atan2f(float y, float x) { return sub_02025590(y, x); }
static inline float sqrtf(float x) { return func_arm9_020287B0(x); }

void func_arm9_02080DA8(Hc2Pad *s, u16 cur)
{
    float rad;
    u16 ang;

    s->prev = s->cur;
    s->cur = cur;
    s->pressed = ~s->prev & s->cur;
    s->released = ~s->cur & s->prev;

    if (s->cur != s->prev) {
        s->cnt28 = 0;
    } else {
        if (s->cnt28 < 0x10) {
            s->cnt28++;
        }
    }
    s->repeat = (s->cnt28 >= 0x10) ? s->cur : s->pressed;

    if (s->cur != s->prev) {
        s->cnt2c = 0;
    } else if (s->cnt28 >= 0x10) {
        if (s->cnt2c < 0x3c) {
            s->cnt2c++;
        }
    }
    s->hold = (s->cnt2c >= 0x3c) ? s->cur : 0;

    if (s->cur != s->prev) {
        s->cnt30 = 0;
    } else if (s->cnt28 >= 0x10) {
        s->cnt30++;
    }
    s->h0a = (s->cnt30 >= 4) ? s->cur : s->pressed;
    if (s->cnt30 >= 4) {
        s->cnt30 = 0;
    }

    switch (s->state38) {
    case 0:
        if (s->pressed != 0) {
            s->h3c = s->x;
            s->h3e = s->y;
            s->cnt34 = 0;
            s->state38 = 1;
        }
        break;
    case 1:
        s->cnt34++;
        if (s->cnt34 > 0x14) {
            s->cnt34 = 0;
            s->state38 = 0;
        } else if (sub_02080ce8(s) != 0) {
            s->h0c = s->pressed;
            s->cnt34 = 0;
            s->state38 = 2;
        }
        break;
    case 2:
        s->h0c = 0;
        s->cnt34 = 0;
        s->state38 = 0;
        break;
    }

    switch (s->state44) {
    case 0:
        if (s->pressed != 0) {
            s->h48 = s->x;
            s->h4a = s->y;
            s->h4c = s->sx;
            s->h4e = s->sy;
            s->cnt40 = 0;
            s->state44 = 1;
        }
        break;
    case 1:
        s->cnt40++;
        if (s->cnt40 > 0x14) {
            s->cnt40 = 0;
            s->state44 = 0;
        } else if (sub_02080d48(s) != 0) {
            s->h0e = s->released;
            s->cnt40 = 0;
            s->state44 = 2;
        }
        break;
    case 2:
        s->h0e = 0;
        s->cnt40 = 0;
        s->state44 = 0;
        break;
    }

    if (s->released != 0) {
        rad = atan2f(s->y - s->ly, s->x - s->lx);
        ang = sub_02082060(rad * (180.0 / PI), 0);
        s->dist = sqrtf((s->lx - s->x) * (s->lx - s->x) + (s->ly - s->y) * (s->ly - s->y));
        s->angle = ang;
        s->flag = s->dist > 10;
    } else {
        s->flag = 0;
    }
}
