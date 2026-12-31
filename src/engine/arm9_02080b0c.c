/* arm9 0x02080B0C-0x02080B84, 2 functions: start of the sound. From src/arm9/func_<ADDR>.c. No compiler flag. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals_g.h"

/* The functions reach the variables from 0x0218EA78, the start of the .bss. arm9_020497b0 loads 0x0218EA7C by its own address,
 * so the sound heap's handle is a variable of its own, and the words in front of it and behind it are two others. No function
 * of the ROM reads them; only their place is known. The compiler sorts by size and puts the second of three equal ones first. */
s32 D_0218EA7C = 0;                  /* handle of the sound heap */
s32 D_0218EA78 = 0;
s32 D_0218EA80 = 0;
/* the uninitialised ones are defined from the highest address down */
static u8 sMemory_0218EB14[0x5F000]; /* memory of the sound heap */
static u8 sArchive_0218EA84[0x90];   /* sound archive object (NNSSndArc by its use, GUESS) */

/* 0x02080B0C */
void func_arm9_02080B0C(void) {
    s32 v;
    sub_020c2a5c();
    v = sub_020c46dc(sMemory_0218EB14, 0x5f000);
    D_0218EA7C = v;
    sub_020c4300(sArchive_0218EA84, "/dat/snd/sound_data.sdat", v, 0);
    if (sub_020c5538(D_0218EA7C) == 0) {
        sub_02006fdc();
    }
    sub_020c6790(10, D_0218EA7C);
}

/* 0x02080B78 */
void func_arm9_02080B78(void)
{
    sub_020c2a28();
}
