/* ov03_022347bc: the last scene of the Wi-Fi setup screen (sceneend.c of Nintendo's DWC utility): fades out and frees everything.
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

void func_ov03_022347BC(void);

/* 0x02234840 DWCi_SceneEnd */
void func_ov03_02234840(void)
{
    func_ov03_0224ADEC(3, 1, 0x3f, 20);
    func_ov03_0224ADEC(3, 0, 0x3f, 20);
    func_ov03_02233B00(func_ov03_022347BC);
}

/* 0x022347BC endScene */
void func_ov03_022347BC(void)
{
    if (func_ov03_0224AECC(1) == 0 && func_ov03_0224AECC(0) == 0) {
        func_ov03_0224CBE4(0, 0);
        func_ov03_0224CBE4(1, 0);
        func_ov03_0224AA64(1);
        func_ov03_0224AA64(0);
        func_ov03_0223006C();
        func_ov03_0222FF48();
        func_ov03_022340CC(data_02253A7C);
        func_ov03_0223415C();
        func_ov03_02244CBC();
        func_ov03_02233A2C();
    }
}
