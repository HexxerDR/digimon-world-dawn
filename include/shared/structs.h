#ifndef SHARED_STRUCTS_H
#define SHARED_STRUCTS_H
/* Types that cross a function border BY VALUE and therefore need one definition.
   Neutral names. Everything passed by pointer is `void *` in the shared prototypes; its fields stay in the file that
   uses them. */
#include "types.h"

/* Rectangle by value: x, y, width, height, all signed. 0202B6E8, 0202B618 and 020D1348 return it through a hidden pointer;
   0204FF5C and 0204FFE4 hand it on to 0205006C, that one to 0204AE50, which reads all four with ldrsh. One type: 02050654
   uses the same stack variable for the result of 0202B618 and for the argument of 0204FF5C. */
typedef struct Rect16 {
    s16 x;
    s16 y;
    s16 w;
    s16 h;
} Rect16;

/* Four halfwords that are not such a rectangle or not known to be one: rows of tables, touch areas (left, top, right,
   bottom). No function takes them by value. */
typedef struct Quad16 {
    s16 a;
    s16 b;
    s16 c;
    s16 d;
} Quad16;

/* State of the Digimon list (file 020E8F24), 0x14 bytes: first argument of 020E8FEC and fourth of 020E905C, by value;
   020E9424 writes it back. The matched definition of 020E8FEC had five words because it only hands them on; the fields are
   proven by the loads of 020E905C (ldrsh at +8) and 020E946C (ldrsh at +0xa, +0xc, +0xe) and by the strh of 020E9424
   */
typedef struct DigimonListState {
    s32 pages; /* bit n = page n can be chosen, n 0 to 6 */
    s32 page;
    s16 sort; /* 0x08: 0 to 3, order of 020EA6DC */
    s16 cursor; /* 0x0a: number of the entry */
    s16 top; /* 0x0c: first entry shown */
    s16 row; /* 0x0e: cursor - top */
    void *selected; /* 0x10: record that is drawn in another colour, or 0; 020E9424 leaves it alone */
} DigimonListState;
typedef DigimonListState Words5; /* old name; ov12, ov14 and ov16 have it in a union */

/* One fixed-point word by value, 0207C414 (matched definition). */
typedef struct Fx32 {
    s32 v;
} Fx32;

#endif
