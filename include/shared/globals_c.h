#ifndef SHARED_GLOBALS_C_H
#define SHARED_GLOBALS_C_H
/* Variables of the arm9 module that ov06 and ov07 use and globals.h / globals_b.h do not declare (,
   stage B). One name, type and extent per address. Owner = the file that file_map.json gives. */
#include "types.h"
#include "shared/structs_c.h"

extern const u32 D_0210D5D0[]; /* text table for 0203D714; owner arm9_0203bfa8, .rodata, 0x53C8 bytes (405 texts, the last ends at 02112986) */
extern s32 D_02134BD8; /* task of the second window of ov06, 0 = none. Owner arm9_0202a56c: it defines both, but does not use them */
extern s32 D_02134BDC; /* task of the first window of ov06; only ov06 and 020E98FC use it */
extern u16 D_0214B004; /* owner arm9_0203e12c */
extern s32 D_0214B008; /* owner arm9_0203e12c: one of four words, 0203E12C and others set 0214B00C, 0214B010 and 0214B014 alone */

#endif
