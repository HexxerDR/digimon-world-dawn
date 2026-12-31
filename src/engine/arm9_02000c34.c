/* arm9 0x02000C34-0x02000D40, 1 function: NitroMain, the start of the game. From src/arm9/func_02000C34.c.
 * It stands here because the linker script of the SDK puts OBJECT(NitroMain,*) behind crt0.o and the version strings; the
 * source file it belongs to has its other functions elsewhere. No variables of its own. */
#include "types.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_i.h"
#include "shared/arm9_lib_f.h"
#include "shared/globals_e.h"

/* not in the shared headers yet; types from the definitions in the merged files */
void sub_02080548(void);                                    /* start-up of the hardware and the heaps */
void sub_02049b14(void);
void sub_0204bbe8(void);
void sub_0203e12c(void);
void sub_0202a5b0(void);
void sub_0207d87c(void);
void sub_020498a0(void);
void sub_0202a56c(void);
void sub_020cf2e0(void);
s32 sub_0203e5e0(s32 script, s32 i);
void sub_020821c0(void);                                    /* runs the tasks */
void sub_02080828(void);                                    /* reads the keys */
void sub_02080b78(void);
void sub_0200d6b4(u32 trigger, u32 logic, u16 keyIntrPlus); /* PM_GoSleepMode */
void sub_020ee444(void);

/* PAD_DetectFold of the SDK: is the lid closed */
static inline s32 PadFold_02000C34(void)
{
    return (s32)((*(volatile u16 *)0x27fffa8 & 0x8000) >> 15);
}

/* 0x02000C34 */
void func_arm9_02000C34(void)
{
    sub_02080548();
    sub_02082320(sub_02006c00, 0xf006);
    sub_020dd26c(0x10);
    sub_02082320(sub_02080b78, 0xf009);
    sub_02082320(sub_02080828, 0xf009);
    sub_02049b14();
    sub_0204bbe8();
    sub_0203e12c();
    sub_0202a5b0();
    sub_0207d87c();
    sub_020498a0();
    sub_0202a56c();
    sub_020cf2e0();
    sub_0203e5e0(0, 1);
    sub_02049a58();

    for (;;) {
        sub_020821c0();
        if (sub_02080aac() == 0x30c) {
            if ((D_0214C324 & 2) && (D_0214C324 & 0x100)) {
                sub_02049a88();
            }
        }
        if (!(D_0214C324 & 0x80) && !(D_0214C324 & 8) && PadFold_02000C34()) {
            D_0214C324 |= 0x10;
            if (D_0214C324 & 4) {
                sub_0200d6b4(0xc, 0, 0);    /* wakes up by the lid or the card */
            } else {
                sub_020ee444();
            }
        }
    }
}
