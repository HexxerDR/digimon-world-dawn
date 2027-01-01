/* sceneSetTestComplete.c (ov03, 0x02241FA0): "the connection test succeeded" of the Wi-Fi setup screen (scenesettestcomp.c of Nintendo's DWC utility); the message
 * stays for 180 frames. Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5lo4.h"

/* 0x02253B2C */
u8 scenesettestcomp_Count; /* the frames so far */

void scenesettestcomp_wait(void);
void scenesettestcomp_endScene1(void);
void scenesettestcomp_endScene(void);
void scenesettestcomp_draw(void);
void scenesettestcomp_procScene(void);
void scenesettestcomp_procInit1(void);
void scenesettestcomp_procInit(void);
void scenesettestcomp_initGraphics(void);

/* 0x02242248 DWCi_SceneSetTestCompletet */
void DWCi_SceneSetTestCompletet(void)
{
    scenesettestcomp_Count = 0;
    scenesettestcomp_initGraphics();
    DWCi_CMNlMsgDraw(0x2d);
    DWCi_ChangeScene(scenesettestcomp_procInit);
}

/* 0x022421C4 initGraphics */
void scenesettestcomp_initGraphics(void)
{
    DWCi_CMNlLoadResource("char/xb4Multi.nsc.l", GX_LoadBG2Scr);
    reg_G2S_DB_BG0CNT = (reg_G2S_DB_BG0CNT & ~3) | 3;
    reg_G2S_DB_BG1CNT = (reg_G2S_DB_BG1CNT & ~3) | 3;
    reg_G2_BG1CNT = (reg_G2_BG1CNT & ~3) | 3;
    reg_G2_BG2CNT = (reg_G2_BG2CNT & ~3) | 3;
}

/* 0x02242188 procInit */
void scenesettestcomp_procInit(void)
{
    DWCi_EFFlFade(2, 0, 0x15, 8);
    DWCi_GXlVisible(0, 0x15);
    DWCi_ChangeScene(scenesettestcomp_procInit1);
}

/* 0x02242158 procInit1 */
void scenesettestcomp_procInit1(void)
{
    if (DWCi_EFFlCheck(0) == 0) {
        DWCi_ChangeScene(scenesettestcomp_procScene);
    }
}

/* 0x02242140 procScene */
void scenesettestcomp_procScene(void)
{
    scenesettestcomp_wait();
    scenesettestcomp_draw();
}

/* 0x0224213C draw */
void scenesettestcomp_draw(void)
{
}

/* 0x022420DC endScene */
void scenesettestcomp_endScene(void)
{
    s32 from;

    DWCi_GetParam2_(0, &from);
    if (from != 0) {
        DWCi_STEPlEnd();
    }
    DWCi_EFFlFade(3, 1, 1, 8);
    DWCi_EFFlFade(3, 0, 0x15, 8);
    DWCi_ChangeScene(scenesettestcomp_endScene1);
}

/* 0x02242020 endScene1: back to the settings of the connection, or to the menu */
void scenesettestcomp_endScene1(void)
{
    s32 from;

    if (DWCi_EFFlCheck(1) != 0 || DWCi_EFFlCheck(0) != 0) {
        return;
    }
    if (!DWCi_STEPlIsEnd()) {
        return;
    }
    DWCi_FNTlDeleteBgLcd(0);
    DWCi_COMMENTlDelete();
    DWCi_GXlInvisible(1, 1);
    DWCi_GXlInvisible(0, 0x15);
    DWCi_SetParam_(2, 1);
    DWCi_GetParam2_(0, &from);
    if (from == 0) {
        DWCi_SetParam2_(0, 0);
        DWCi_ChangeScene(DWCi_SceneSetList);
    } else {
        DWCi_ChangeScene(DWCi_SceneMenu);
    }
}

/* 0x02241FA0 wait: a utility that was started with the settings (entry 1) ends here, unless the test came from their list (from 0) */
void scenesettestcomp_wait(void)
{
    s32 from;

    scenesettestcomp_Count++;
    if (scenesettestcomp_Count >= 180) {
        DWCi_GetParam2_(0, &from);
        switch (DWCi_Entry()) {
        case 0:
            break;
        case 1:
            if (from != 0) {
                DWCi_ChangeScene(DWCi_SceneEnd);
                return;
            }
            break;
        }
        DWCi_ChangeScene(scenesettestcomp_endScene);
    }
}
