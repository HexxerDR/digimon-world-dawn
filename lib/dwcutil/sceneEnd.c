/* sceneEnd.c (ov03, 0x022347BC): the last scene of the Wi-Fi setup screen (sceneend.c of Nintendo's DWC utility): fades out and frees everything.
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

void sceneend_endScene(void);

/* 0x02234840 DWCi_SceneEnd */
void DWCi_SceneEnd(void)
{
    DWCi_EFFlFade(3, 1, 0x3f, 20);
    DWCi_EFFlFade(3, 0, 0x3f, 20);
    DWCi_ChangeScene(sceneend_endScene);
}

/* 0x022347BC endScene */
void sceneend_endScene(void)
{
    if (DWCi_EFFlCheck(1) == 0 && DWCi_EFFlCheck(0) == 0) {
        DWCi_TSKlOperate(0, 0);
        DWCi_TSKlOperate(1, 0);
        DWCi_CEINlRelease(1);
        DWCi_CEINlRelease(0);
        DWCi_HLlEnd();
        DWCi_FOCUSlEnd();
        DWCi_MSGlRelease(DWCiMsgCmn);
        DWCi_MSGlEnd();
        DWCi_SETTIGNlEnd();
        DWCi_EndUtility();
    }
}
