#ifndef SHARED_GLOBALS_E_H
#define SHARED_GLOBALS_E_H
/* Data that several files of merge wave 2 share and globals.h, _b, _c, _d do not declare.
   Owner = the file whose section holds the object. Widths are proven by the loads in the ROM. */
#include "types.h"
#include "shared/structs_e.h"

/* stage A */
/* Owner not known */
extern u8 D_021349D8[]; /* 0x58 bytes, state of the hash functions 0200BC20 to 0200BDD8 */
extern Table0213D5AC D_0213D5AC; /* owner arm9_02034438 */
extern u16 D_0214C324; /* flags; owner arm9_020497b0 */
extern s32 D_021699F0; /* task id of 0202D068, goes to 02082478; owner arm9_0204e458 */

#endif
