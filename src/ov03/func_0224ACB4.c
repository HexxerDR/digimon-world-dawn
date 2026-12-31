#include "types.h"

/* dwcutilui effect.c: taskFade */

typedef struct {
    u8 pad00[4];
    s16 frame;
    u16 length;
    u8 type;
    u8 active;
} Ov03Fade;

extern u8 *data_02253BA0;

s32 sub_02000d98(s32, s32);
void sub_020027f4(s32, s32);
void sub_0224cc54(s32, s32);

void func_ov03_0224ACB4(s32 task, void *arg)
{
    u8 flags[4] = { 0x11, 0x10, 0x01, 0x00 };
    s8 end[4] = { 0, -16, 0, 16 };
    Ov03Fade *fade = arg;
    int brightness;

    fade->frame++;
    brightness = sub_02000d98(fade->frame * 16, fade->length);
    if (flags[fade->type] & 1) {
        brightness = 16 - brightness;
    }
    if (flags[fade->type] & 0x10) {
        brightness = -brightness;
    }
    if ((u8 *)fade == data_02253BA0) {
        sub_020027f4(0x4001050, brightness);
    } else {
        sub_020027f4(0x4000050, brightness);
    }
    if (fade->frame >= fade->length) {
        if ((u8 *)fade == data_02253BA0) {
            sub_020027f4(0x4001050, end[fade->type]);
        } else {
            sub_020027f4(0x4000050, end[fade->type]);
        }
        fade->active = 0;
        sub_0224cc54(1, task);
    }
}
