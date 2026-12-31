/* Text tables of the overlays for 0203D714, which adds the i-th distance (from the start of the table) to the address of
 * the table. The texts are numbers of letters (0x20 = A, 0x3a = a, 0 = space, 0xfffd = new line, 0xfff0 to 0xfff2 = inserted text), each
 * ends with 0xffff.
 * Aligned as in the installed files: the compiler leaves the code of functions that use such an object alone, and the ROM shows that in
 * their users (constants kept, loops entered at their test; for example ov08 0x02287BA8, 0x02288448, 0x0228A078). */
#ifndef SHARED_OVERLAY_TEXTS_H
#define SHARED_OVERLAY_TEXTS_H
#include "types.h"

typedef struct {
    u32 offset[79];
    u16 text[1427];
} CombineTexts;
extern const CombineTexts g_0228BF28 __attribute__((aligned(4)));       /* ov08: combining two Digimon; ov13 0x022AA55C holds the same bytes */

typedef struct {
    u32 offset[86];
    u16 text[885];
} GoodsTexts;
extern const GoodsTexts D_0228F19C __attribute__((aligned(4)));         /* ov09: names of the farm goods, number = result of 020CE934 */

typedef struct {
    u32 offset[114];
    u16 text[1569];
} ShopTexts;
extern const ShopTexts D_0228F9E0 __attribute__((aligned(4)));          /* ov09: questions, answers and labels of the shops */

#endif
