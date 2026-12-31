#ifndef SHARED_GLOBALS_H_H
#define SHARED_GLOBALS_H_H
/* Variables of the arm9 module that several files of merge wave 3 (S14, S15, S16, O8, O9) use and globals.h, _b to _e do not
   declare. One name, type and extent per address. Data that only one file uses is not here: that file
   defines it. */
#include "types.h"
#include "shared/structs_h.h"

/* Owner: the session file 020DBDA0 to 020DD0AC (O9; file_map.json counts it to arm9_020da278 and gives 021FA828 and
   021FA838 to arm9_020dd26c). Three variables: each has its own literal */
typedef struct WirelessRoot {
    u8 infoSize; /* bytes used in D_021FA838 */
    /* 0x04. volatile (the pointer, not the session): the ROM of 020DBF34 loads the pointer again in each arm of its last if (020DBFD0,
       020DBFE8); without it the compiler loads it once in front of the branch, whatever the form (an accessor, inline functions,
       two returns). This one declaration serves all 23 functions of the owner */
    WirelessSession *volatile session;
} WirelessRoot;
extern WirelessRoot D_021FA820;
extern FriendName D_021FA828; /* own name; 021FA82A = its text (020DDD3C, 020DF67C) */
extern u8 D_021FA838[0x40]; /* own bytes for 020DC114 */

/* Owner arm9_02034438 (0x284 bytes there): the loaded file dat/ec/iNN.bin, 20 records of 0x20 bytes */
extern u8 D_0213D328[0x284];
/* Owner arm9_0202e748: number of the record that was read last; 020CE888 compares it with its argument */
extern u16 D_02134BE0;

/* Owner arm9_data_0211803c, a file that holds only this table (.rodata between arm9_0203bfa8 and arm9_0203e12c): place of each
   letter in the alphabet, for comparing two texts. Its only reader is 020CCF04 */
extern const u16 g_0211803C[0x66];

#endif
