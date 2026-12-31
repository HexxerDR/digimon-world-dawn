/* arm9 0x02080718-0x02080818, 5 functions: the heaps. From src/arm9/func_<ADDR>.c. Compiler flag: -ipa file.
 * A file of its own: the functions reach all five words from the start of the .bss, 0x0218EA0C, while
 * 0x02080548 in front of them loads 0x0218EA0C and 0x0218EA10 by their own addresses, as every other file does. */
#include "types.h"
#include "shared/arm9_game.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"

/* equal sizes: the compiler puts the first one behind the others */
static s32 D_0218EA1C;   /* handle of the small heap */
s32 g_0218EA0C;          /* handle of the main heap */
u32 g_0218EA10;          /* most bytes in use */
static s32 D_0218EA14;   /* free size of the new heap */
static s32 D_0218EA18;   /* blocks allocated */

/* 0x02080718 */
void func_arm9_02080718(void) {
    void *a;
    void *b;
    void *r4;
    void *v;
    u32 size;
    s32 t;
    s32 u;

    a = sub_02005d8c(0, 0x400, 0x10);
    r4 = sub_02006058(0);
    v = sub_0200606c(0);
    size = ((u32)v & ~0xf) - (((u32)r4 + 0xf) & ~0xf);
    b = sub_02005d8c(0, size, 0x10);
    t = sub_020c6db8(a, 0x400, 0);
    D_0218EA1C = t;
    u = sub_020c6db8(b, size, 0);
    g_0218EA0C = u;
    D_0218EA14 = sub_020c6d00(u);
    g_0218EA10 = 0;
}

/* 0x020807B4 */
void func_arm9_020807B4(void)
{
    D_0218EA18++;
}

/* 0x020807CC */
void func_arm9_020807CC(void)
{
    D_0218EA18--;
}

/* 0x020807E4 */
s32 func_arm9_020807E4(void)
{
    return D_0218EA18;
}

/* 0x020807F4 */
s32 func_arm9_020807F4(void)
{
    s32 r = sub_020c6d00(g_0218EA0C);
    return D_0218EA14 - r;
}
