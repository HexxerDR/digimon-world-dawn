#include "types.h"

typedef struct {
    s32 id;
    u8 pad4[0x1c];
} Ent020D0690;

typedef struct {
    u8 b0 : 1;
    u8 b1 : 1;
    u8 pad1[7];
    Ent020D0690 *ents;
    s32 count;
    u8 pad10[0x20];
    s32 w30;
} Self020D0690;

typedef struct {
    u8 pad0[0x1a];
    u16 h1a;
} Cb020D0690Q;

Cb020D0690Q *sub_020d1054(s32, s32);
void sub_020d100c(s32, s32, s32);
void sub_020d1030(s32, s32, s32);
void *sub_020d05f8(void *);

void *func_arm9_020D0690(Self020D0690 *self, u8 *p)
{
    s32 start;
    s32 end;
    s32 i;
    s32 sb;
    Cb020D0690Q *q;

    sb = (*(s16 *)(p + 4) != 0);
    start = *(s16 *)(p + 2);
    if (start < 0) {
        start = 0;
        end = self->count;
    } else {
        end = start + 1;
    }
    self->w30 = 1;
    for (i = start; i < end; i++) {
        q = sub_020d1054(self->b1 != 1, self->ents[i].id);
        if (sb == 0) {
            if (q->h1a & 0x10) {
                self->w30 = 0;
            }
            sub_020d100c(self->b1 != 1, self->ents[i].id, 0x10);
        } else {
            if (!(q->h1a & 0x10)) {
                self->w30 = 0;
            }
            sub_020d1030(self->b1 != 1, self->ents[i].id, 0x10);
        }
    }
    return sub_020d05f8(p);
}
