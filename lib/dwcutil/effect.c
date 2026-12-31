/* ov03_0224ac0c: fades of the two screens of the Wi-Fi setup screen (effect.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

#define ALL_PLANES 0x3f

typedef struct {
    Ov03Task *task;
    s16 frame;
    u16 length;
    u8 type;
    u8 active;
} Ov03Fade;

Ov03Fade *data_02253BA0; /* of the sub screen, then of the main screen */

void func_ov03_0224AC0C(Ov03Task *task, void *arg);
void func_ov03_0224ACB4(Ov03Task *task, void *arg);

/* 0x0224AF04 DWCi_EFFlInit: both screens white */
void func_ov03_0224AF04(void)
{
    data_02253BA0 = func_ov03_0224BB24(sizeof(Ov03Fade) * 2, 4);
    sub_0200283c(&reg_G2_BLDCNT, ALL_PLANES, 16);
    sub_0200283c(&reg_G2S_DB_BLDCNT, ALL_PLANES, 16);
}

/* 0x0224AEF0 DWCi_EFFlEnd */
void func_ov03_0224AEF0(void)
{
    func_ov03_0224BAD4(&data_02253BA0);
}

/* 0x0224AECC DWCi_EFFlCheck */
s32 func_ov03_0224AECC(s32 screen)
{
    Ov03Fade *fade;

    if (screen == 1) {
        fade = data_02253BA0;
    } else {
        fade = data_02253BA0 + 1;
    }
    return fade->active;
}

/* 0x0224ADEC DWCi_EFFlFade */
BOOL func_ov03_0224ADEC(s32 type, s32 screen, s32 planes, s32 frames)
{
    s8 start[4] = { -16, 0, 16, 0 };
    Ov03Fade *fade;

    if (screen == 1) {
        fade = data_02253BA0;
    } else {
        fade = data_02253BA0 + 1;
    }
    if (fade->active) {
        return 0;
    }
    if (screen == 1) {
        sub_0200283c(&reg_G2S_DB_BLDCNT, planes, start[type]);
    } else {
        sub_0200283c(&reg_G2_BLDCNT, planes, start[type]);
    }
    fade->task = func_ov03_0224CD08(1, func_ov03_0224ACB4, fade, 200);
    fade->frame = 0;
    fade->type = type;
    fade->length = frames;
    fade->active = 1;
    return 1;
}

/* 0x0224ACB4 taskFade */
void func_ov03_0224ACB4(Ov03Task *task, void *arg)
{
    u8 flags[4] = { 0x11, 0x10, 0x01, 0x00 }; /* bit 0: towards the normal picture; bit 4: dark */
    s8 end[4] = { 0, -16, 0, 16 };
    Ov03Fade *fade = arg;
    s32 brightness;

    fade->frame++;
    brightness = sub_02000d98(fade->frame * 16, fade->length);
    if (flags[fade->type] & 1) {
        brightness = 16 - brightness;
    }
    if (flags[fade->type] & 0x10) {
        brightness = -brightness;
    }
    if (fade == data_02253BA0) {
        sub_020027f4(&reg_G2S_DB_BLDCNT, brightness);
    } else {
        sub_020027f4(&reg_G2_BLDCNT, brightness);
    }
    if (fade->frame >= fade->length) {
        if (fade == data_02253BA0) {
            sub_020027f4(&reg_G2S_DB_BLDCNT, end[fade->type]);
        } else {
            sub_020027f4(&reg_G2_BLDCNT, end[fade->type]);
        }
        fade->active = 0;
        func_ov03_0224CC54(1, task);
    }
}

/* 0x0224AC50 DWCi_EFFlWait: as if the sub screen were fading */
BOOL func_ov03_0224AC50(s32 frames)
{
    Ov03Fade *fade = data_02253BA0;

    if (fade->active) {
        return 0;
    }
    fade->task = func_ov03_0224CD08(1, func_ov03_0224AC0C, fade, 200);
    fade->frame = 0;
    fade->length = frames;
    fade->active = 1;
    return 1;
}

/* 0x0224AC0C taskWait */
void func_ov03_0224AC0C(Ov03Task *task, void *arg)
{
    Ov03Fade *fade = arg;

    fade->frame++;
    if (fade->frame >= fade->length) {
        fade->active = 0;
        func_ov03_0224CC54(1, task);
    }
}
