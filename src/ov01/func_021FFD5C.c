#include "types.h"

/* 16-slot sprite list entry (same layout as the sister game's list sprites). */
typedef struct {
    s16 x;
    s16 y;
    s32 flags;
    s32 slot;
    s32 sprite;
} ListSprite_02227C1C;

extern ListSprite_02227C1C DAT_02227C1C[16];
extern u8 DAT_02207540;
extern s16 DAT_02207542;
extern s16 DAT_02207544;

void sub_021ffea0(s32 index);
s32 sub_0207aaa8(s32 kind, s32 x, s32 y, s32 palette, s32 e);
void sub_0207c174(s32 sprite, s32 seq);
void sub_0207c3c8(s32 sprite, s32 x, s32 y);

void func_ov01_021FFD5C(s32 kind, s32 palette, s16 x, s16 y, s16 seq, u32 index)
{
    ListSprite_02227C1C *slot;

    if (index >= 16) {
        return;
    }
    if (DAT_02227C1C[index].flags & 1) {
        sub_021ffea0(index);
    }
    slot = &DAT_02227C1C[index];
    slot->sprite = sub_0207aaa8(kind, x, y, palette, 0);
    slot->flags |= 1;
    slot->slot = index;
    slot->x = x;
    slot->y = y;
    sub_0207c174(slot->sprite, seq);
    sub_0207c3c8(slot->sprite, slot->x + (DAT_02207540 ? 0 : DAT_02207544 * 8),
                 slot->y + (DAT_02207540 ? 0 : DAT_02207542 * 8));
}

