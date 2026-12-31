#include "types.h"

/* Expands the control codes of a message into a newly allocated text: 0xfff0-0xfff7 message slots, 0xffed player
   name, 0xffec name of the current monster, 0xffe7 money. */

#define SAVE_PLAYER_NAME 0x238 /* byte offset of the player name (5 halfwords) in the save block */

typedef struct Work0203C60C {
    u8 unk0[0x80];
    s32 monster;
} Work0203C60C;

typedef struct Mon0203C60C {
    u8 unk0[8];
    s16 name[8];
} Mon0203C60C;

/* Aligned (optimiser off, docs/RECIPES.md): the ROM reloads src[i] in the default case (0x0203C84C) and slot[k] in the
   loop body (0x0203C6E0) with no store in between, and keeps the flag and index zeros in registers. */
extern u8 data_021357C8[];
extern Work0203C60C data_021397C8 __attribute__((aligned(4)));

u16 *func_arm9_0204A05C(u32 size);
u16 *func_arm9_0203DC4C(s16 slot);
Mon0203C60C *func_arm9_02032AE4(s32 id);
unsigned long long func_arm9_0202A5A0(void);
u16 *func_arm9_0203D88C(unsigned long long value, s32 digits, u16 *dst, u32 flags);

u16 *func_arm9_0203C60C(u16 *src, s32 len)
{
    s32 done;
    u16 *dst;
    s32 i;
    s32 j;
    s32 k;
    u16 *slot;
    Mon0203C60C *mon;

    dst = func_arm9_0204A05C(len * 2);
    i = 0;
    done = 0;
    j = 0;
    while (j < len && done == 0) {
        switch (src[i]) {
        case 0xfff0:
        case 0xfff1:
        case 0xfff2:
        case 0xfff3:
        case 0xfff4:
        case 0xfff5:
        case 0xfff6:
        case 0xfff7:
            slot = func_arm9_0203DC4C(src[i] - 0xfff0);
            for (k = 0; slot[k] != 0xffff && slot[k] != 0xfffe; k++, j++) {
                dst[j] = slot[k];
            }
            i++;
            break;
        case 0xffed:
            /* the address is written as in 0x020D915C, which reads the same name */
            for (k = 0; *(u16 *)(data_021357C8 + k * 2 + SAVE_PLAYER_NAME) != 0xffff && k < 5; k++, j++) {
                dst[j] = *(s16 *)(data_021357C8 + k * 2 + SAVE_PLAYER_NAME);
            }
            i++;
            break;
        case 0xffec:
            if (data_021397C8.monster == 0) {
                slot = func_arm9_0203DC4C(0);
                for (k = 0; slot[k] != 0xffff && slot[k] != 0xfffe; k++, j++) {
                    dst[j] = slot[k];
                }
            } else {
                mon = func_arm9_02032AE4(data_021397C8.monster);
                if (mon != 0) {
                    for (k = 0; (u16)mon->name[k] != 0xffff && k < 8; k++, j++) {
                        dst[j] = mon->name[k];
                    }
                }
            }
            i++;
            break;
        case 0xffe7:
            dst = func_arm9_0203D88C(func_arm9_0202A5A0(), 0xc, dst, 1);
            i++;
            break;
        case 0xfffe:
        case 0xffff:
            dst[j] = src[i];
            i++;
            j++;
            done = 1;
            break;
        default:
            dst[j] = src[i];
            i++;
            j++;
            break;
        }
    }
    return dst;
}
