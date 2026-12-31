#include "types.h"

/* Round dial: turns with the stylus, then rolls on to the nearest notch. Angles are 0..255. */

typedef struct Dial {
    u8 unk0[0x1E];
    u8 dragging;   /* 0x1E */
    u8 rolling;    /* 0x1F */
    s16 startX;    /* 0x20 */
    s16 startY;    /* 0x22 */
    s16 startDist; /* 0x24 */
    s16 startArg;  /* 0x26 */
    s16 oldAngle;  /* 0x28 */
    s16 centerX;   /* 0x2A */
    s16 centerY;   /* 0x2C */
    s16 outer;     /* 0x2E */
    s16 inner;     /* 0x30 */
    s16 angle;     /* 0x32 */
    s16 count;     /* 0x34 */
    s16 step;      /* 0x36 */
    s16 unk38;
    s16 selected;  /* 0x3A */
    s16 shake;     /* 0x3C */
    u8 shakeTime;  /* 0x3E */
    u8 pressed;    /* 0x3F */
} Dial;

extern u16 sub_0208113c(void); /* touch held */
extern u16 sub_0208114c(void); /* touch pressed */
extern u16 sub_0208115c(void); /* touch released */
extern u16 sub_0208118c(void); /* touch x */
extern u16 sub_0208119c(void); /* touch y */
extern float sub_020287b0(float);  /* sqrtf */
extern s32 sub_0207ea3c(s16 y, s16 x);
extern s32 sub_0207e918(Dial *d);

void func_arm9_0207E478(Dial *d)
{
    s32 x = -1;
    s32 y = -1;
    s32 dist;
    s32 i;
    s32 found;
    s16 pos;

    if (d->shakeTime) {
        d->shakeTime++;
        if (d->shakeTime % 3) {
            d->shake *= -1;
        }
        if (d->shakeTime >= 12) {
            d->shakeTime = 0;
            d->shake = 0;
            d->rolling = 0;
        }
    }
    if (d->rolling == 1) {
        found = 0;
        d->angle %= 256;
        pos = (d->angle + d->step / 2) % 256;
        for (i = 0; i < d->count; i++) {
            if (d->step * i <= pos && d->step * i + d->step / 2 > pos) {
                d->angle += 4;
                if ((d->angle + d->step / 2) % 256 >= d->step * i + d->step / 2) {
                    d->angle = d->step * i;
                    d->shakeTime = 1;
                    d->shake = 1;
                }
                found = 1;
                break;
            } else if (d->step * i + d->step / 2 < pos && d->step * (i + 1) > pos) {
                d->angle -= 4;
                if ((d->angle + d->step / 2) % 256 <= d->step * i + d->step / 2) {
                    d->angle = d->step * i;
                    d->shakeTime = 1;
                    d->shake = 1;
                }
                found = 1;
                break;
            }
        }
        if (!found) {
            d->rolling = 0;
        }
        d->angle %= 256;
        if (d->angle < 0) {
            d->angle += 256;
        }
    }
    if (sub_0208115c()) {
        d->rolling = 1;
        d->dragging = 0;
        d->pressed = 0;
        d->selected = sub_0207e918(d);
        return;
    }
    if (sub_0208113c()) {
        x = (s16)sub_0208118c();
        y = (s16)sub_0208119c();
    }
    dist = 256.0f * sub_020287b0(((float)x - (float)d->centerX) * ((float)x - (float)d->centerX)
                                 + ((float)y - (float)d->centerY) * ((float)y - (float)d->centerY));
    if (d->inner >= dist / 256 || dist / 256 >= d->outer) {
        d->dragging = 0;
        if (sub_0208114c()) {
            d->pressed = 1;
        }
        d->selected = sub_0207e918(d);
        return;
    }
    if (d->pressed == 1) {
        d->selected = sub_0207e918(d);
        return;
    }
    if (!d->dragging) {
        d->rolling = 0;
        d->dragging = 1;
        d->startX = x;
        d->startY = y;
        d->startDist = dist;
        d->startArg = sub_0207ea3c(((y - d->centerY) << 16) / dist, ((x - d->centerX) << 16) / dist);
        d->oldAngle = d->angle;
        return;
    }
    d->angle = d->oldAngle
               + (d->startArg
                  - sub_0207ea3c(((y - d->centerY) << 16) / dist, ((x - d->centerX) << 16) / dist));
    d->angle %= 256;
    if (d->angle < 0) {
        d->angle += 256;
    }
    d->selected = sub_0207e918(d);
}
