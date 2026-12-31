/* arm9 0x02080548-0x02080718, 4 functions: start-up. From src/arm9/func_<ADDR>.c. No variables of its own.
 * The heaps (arm9_02080718) and the keys (arm9_02080818) are files of their own: 0x02080548 loads
 * 0x0218EA0C and 0x0218EA10 each by its own address, the heap functions reach both from the start of their .bss. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/globals.h"

void func_arm9_02080660(void);
void func_arm9_02080690(void);
void func_arm9_020806E4(void);

/* 0x02080548 */
void func_arm9_02080548(void)
{
    s32 r5;
    void *r4;
    u32 v;
    u32 old;
    u16 ime;

    sub_02005d3c();
    sub_020065d8();
    sub_02006a0c();
    sub_0200e81c();
    sub_02000df0();
    sub_02000f74();
    sub_02000efc();
    reg_GXS_DB_DISPCNT &= ~0x10000;
    sub_02003b94(1, sub_020ee53c);
    sub_02003a04(1);
    ime = reg_OS_IME;
    reg_OS_IME = 1;
    sub_02000f44(1);
    func_arm9_02080660();
    sub_02080718();
    sub_02003a04(0x40000);
    sub_0200ae60(-1);
    r5 = sub_0200ae9c(0, 0);
    r4 = sub_020c6d68(g_0218EA0C, r5, 4);
    if (r4 != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        old = g_0218EA10;
        g_0218EA10 = (v > old) ? v : old;
    }
    sub_0200ae9c(r4, r5);
    sub_020820f0();
    sub_02080818();
    sub_02080bac();
    sub_020811ac();
    sub_02080b0c();
    sub_02006c00();
    sub_02000eb0();
    reg_GXS_DB_DISPCNT |= 0x10000;
}

/* 0x02080660 */
void func_arm9_02080660(void)
{
    func_arm9_020806E4();
    sub_02001784(0x1FF);
    /* video, palette and object memory, fixed addresses (SDK HW_LCDC_VRAM ...) */
    sub_020074a4(0, (void *)0x6800000, 0xA4000);
    sub_02001230();
    func_arm9_02080690();
}

/* 0x02080690 */
void func_arm9_02080690(void) {
    sub_020074a4(0xc0, (void *)0x7000000, 0x400);
    sub_020074a4(0, (void *)0x5000200, 0x200);
    sub_020074a4(0xc0, (void *)0x7000400, 0x400);
    sub_020074a4(0, (void *)0x5000600, 0x200);
}

/* 0x020806E4 */
void func_arm9_020806E4(void)
{
    sub_020014f8();
    sub_020014c0();
    sub_02001460();
    sub_020014e4();
    sub_0200149c();
    sub_0200144c();
    sub_02001410();
    sub_02001438();
    sub_020013e8();
    sub_02001488();
    sub_02001474();
}
