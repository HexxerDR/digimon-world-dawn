#include "types.h"
#include "ov01_w.h"

typedef struct {
    u32 unk0;
    u32 *files;         /* file id per variant */
    u8 pad8[8];
} Entry021FAEDC;

typedef struct {
    u8 pad0[0x10];
    u32 size;
} Image021FAEDC;

typedef struct {
    u16 unk0;
    u16 isSet;
    u16 unk4;
    u16 count;
} Desc021FAEDC;

extern Image021FAEDC *DAT_0220B688[][16];
extern void *DAT_0220DEC8[][16];
extern const Entry021FAEDC DAT_022000BC[];
extern s8 DAT_02201B2C[];
extern s16 DAT_02208468[][8];
extern s8 DAT_0221A808[];
extern s16 DAT_02207692[];

void sub_0207df58(s8 *dst, s8 *fmt, u32 n);
u32 sub_0207dd30(void **out, s8 *name);
void sub_020c7a10(void *file, Image021FAEDC **out);
s16 sub_0204b90c(u8 a, u32 b);

s32 func_ov01_021FAEDC(s16 id, s16 slot, s16 layer, Desc021FAEDC *desc)
{
    s8 name[0x40];
    s32 count;
    s32 i = 0;

    if (desc->isSet == 1) {
        count = desc->count;
    } else {
        count = 1;
    }
    for (; i < count; i++) {
        if (DAT_0220B688[id][i] == NULL) {
            sub_0207df58(name, DAT_02201B2C, DAT_022000BC[id].files[i]);
            sub_0207dd30(&DAT_0220DEC8[id][i], name);
            sub_020c7a10(DAT_0220DEC8[id][i], &DAT_0220B688[id][i]);
        }
    }
    if (DAT_02208468[id][layer] == -1) {
        DAT_02208468[id][layer] = sub_0204b90c(slot, DAT_0220B688[id][0]->size >> 5);
    }
    if (DAT_0221A808[id] == -1) {
        DAT_0221A808[id] = slot;
    }
    DAT_02207692[id]++;
    return DAT_02208468[id][layer];
}
