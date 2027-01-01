/* effect.c (ov03, 0x0224AC0C): fades of the two screens of the Wi-Fi setup screen (effect.c of Nintendo's DWC utility). Our own C.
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

/* 0x02253BA0 */
Ov03Fade *MemEffect; /* of the sub screen, then of the main screen */

void taskWait(Ov03Task *task, void *arg);
void taskFade(Ov03Task *task, void *arg);

/* 0x0224AF04 DWCi_EFFlInit: both screens white */
void DWCi_EFFlInit(void)
{
    MemEffect = DWCi_HEAPlAllocEx(sizeof(Ov03Fade) * 2, 4);
    G2x_SetBlendBrightness_(&reg_G2_BLDCNT, ALL_PLANES, 16);
    G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, ALL_PLANES, 16);
}

/* 0x0224AEF0 DWCi_EFFlEnd */
void DWCi_EFFlEnd(void)
{
    DWCi_HEAPlFree_(&MemEffect);
}

/* 0x0224AECC DWCi_EFFlCheck */
s32 DWCi_EFFlCheck(s32 screen)
{
    Ov03Fade *fade;

    if (screen == 1) {
        fade = MemEffect;
    } else {
        fade = MemEffect + 1;
    }
    return fade->active;
}

/* 0x0224ADEC DWCi_EFFlFade */
BOOL DWCi_EFFlFade(s32 type, s32 screen, s32 planes, s32 frames)
{
    s8 start[4] = { -16, 0, 16, 0 };
    Ov03Fade *fade;

    if (screen == 1) {
        fade = MemEffect;
    } else {
        fade = MemEffect + 1;
    }
    if (fade->active) {
        return 0;
    }
    if (screen == 1) {
        G2x_SetBlendBrightness_(&reg_G2S_DB_BLDCNT, planes, start[type]);
    } else {
        G2x_SetBlendBrightness_(&reg_G2_BLDCNT, planes, start[type]);
    }
    fade->task = DWCi_TSKlForm(1, taskFade, fade, 200);
    fade->frame = 0;
    fade->type = type;
    fade->length = frames;
    fade->active = 1;
    return 1;
}

/* 0x0224ACB4 taskFade */
void taskFade(Ov03Task *task, void *arg)
{
    u8 flags[4] = { 0x11, 0x10, 0x01, 0x00 }; /* bit 0: towards the normal picture; bit 4: dark */
    s8 end[4] = { 0, -16, 0, 16 };
    Ov03Fade *fade = arg;
    s32 brightness;

    fade->frame++;
    brightness = FX_DivS32(fade->frame * 16, fade->length);
    if (flags[fade->type] & 1) {
        brightness = 16 - brightness;
    }
    if (flags[fade->type] & 0x10) {
        brightness = -brightness;
    }
    if (fade == MemEffect) {
        G2x_ChangeBlendBrightness_(&reg_G2S_DB_BLDCNT, brightness);
    } else {
        G2x_ChangeBlendBrightness_(&reg_G2_BLDCNT, brightness);
    }
    if (fade->frame >= fade->length) {
        if (fade == MemEffect) {
            G2x_ChangeBlendBrightness_(&reg_G2S_DB_BLDCNT, end[fade->type]);
        } else {
            G2x_ChangeBlendBrightness_(&reg_G2_BLDCNT, end[fade->type]);
        }
        fade->active = 0;
        DWCi_TSKlDelete(1, task);
    }
}

/* 0x0224AC50 DWCi_EFFlWait: as if the sub screen were fading */
BOOL DWCi_EFFlWait(s32 frames)
{
    Ov03Fade *fade = MemEffect;

    if (fade->active) {
        return 0;
    }
    fade->task = DWCi_TSKlForm(1, taskWait, fade, 200);
    fade->frame = 0;
    fade->length = frames;
    fade->active = 1;
    return 1;
}

/* 0x0224AC0C taskWait */
void taskWait(Ov03Task *task, void *arg)
{
    Ov03Fade *fade = arg;

    fade->frame++;
    if (fade->frame >= fade->length) {
        fade->active = 0;
        DWCi_TSKlDelete(1, task);
    }
}
