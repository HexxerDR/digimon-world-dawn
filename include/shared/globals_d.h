#ifndef SHARED_GLOBALS_D_H
#define SHARED_GLOBALS_D_H
/* Variables of the arm9 module that ov13, ov07 file 0229DC28 and ov02 file 02227E20 use and globals.h, _b and _c do not
   declare (stage C). One name, type and extent per address. Owner = the file that file_map.json gives.
   Not here: 02251710 (ov02, .rodata, 4 bytes). The only literal with this address in the ROM is in 0222F3EC, so it is own
   data of ov02 file 02227E20. */
#include "types.h"

/* Owner arm9_020540a4. Bits, 02054914 writes them. An object of its own like 0216C5C4 in
   globals_b.h: ov02 02231F9C loads this address itself */
extern u8 data_0216C5AA;

/* Owner arm9_020c9fc0. State of the menu that ov13 draws: 0x40 = done, 0x80. A variable of its own: ov08 and ov13 load the address
   and use this byte only, and in the owner 020CC4C8 needs list (021F7C30) and count (021F7C2C) as objects of their own
   (scene_switch_020cb754.c; ) */
extern u8 data_021F7C24;
/* The same owner, four entries: the next variable starts at 021F7C40. 020CC888 writes seven and ov13 reads five of them, that is
   an error of the original */
extern u16 data_021F7C38[4];

#endif
