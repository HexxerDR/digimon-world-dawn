/* Merged source file: arm9 0x020DD26C-0x020DD308, 4 functions, with the file's own variable.
 * Start of the wireless code: makes the session and the two tasks that keep it running.
 *   .bss 0x021FA87C-0x021FA884
 * Compiler 2.0/sp1p5, like the two files behind it. The border at 020DD308 comes from the data: these 8 bytes stand before
 * the 4 bytes of 021FA884, and sizes rise inside one file. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_i.h"

/* A task object of 02082320, as far as this file uses it */
typedef struct {
    u8 unk0[0x10];
    void (*end)(void); /* 0x10 */
} Task;

/* ---- functions of this file ---- */

void func_arm9_020DD26C(s32 id);
void func_arm9_020DD2C4(void);
void func_arm9_020DD2D0(void);
void func_arm9_020DD2DC(void);

/* ---- variables ---- */

static u32 D_021FA87C[2]; /* ids of the two tasks */

/* 0x020DD26C */
void func_arm9_020DD26C(s32 id)
{
    Task *p;

    sub_020dbe38(id);
    p = sub_02082320(func_arm9_020DD2C4, 0x400);
    p->end = func_arm9_020DD2DC;
    D_021FA87C[0] = sub_020824b8(p);
    p = sub_02082320(func_arm9_020DD2D0, 0xf007);
    D_021FA87C[1] = sub_020824b8(p);
}

/* 0x020DD2C4 */
void func_arm9_020DD2C4(void)
{
    sub_020dbe7c();
}

/* 0x020DD2D0 */
void func_arm9_020DD2D0(void)
{
    sub_020dbebc();
}

/* 0x020DD2DC */
void func_arm9_020DD2DC(void)
{
    u32 v = D_021FA87C[1];

    if (v == 0) {
        return;
    }
    sub_020823e8(v);
    D_021FA87C[1] = 0;
}
