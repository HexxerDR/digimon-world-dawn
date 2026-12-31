#include "types.h"

typedef struct Window020688C0 {
    u8 pad0[0xe];
    s16 x;                  /* 0x0E */
    s16 y;                  /* 0x10 */
} Window020688C0;

typedef struct Config020688C0 {
    u8 window;
    u8 pad1;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u16 pad6;
    s32 unk8;
    u16 frameAnim;          /* 0x0C */
    u16 cursorAnim;         /* 0x0E */
    u16 unk10;
    u16 digitAnim;          /* 0x12 */
    u16 unk14;
    u16 unk16[5];
    s16 unk20;
    s16 unk22;
    s16 unk24;
    u16 unk26;
    u16 flags;              /* 0x28 */
} Config020688C0;

typedef struct Slot020688C0 {
    u8 window;              /* 0x00 */
    u8 state;
    s16 x;                  /* 0x02 */
    s16 y;                  /* 0x04 */
    u16 pad6;
    s32 unk8;
    s32 frame;              /* 0x0C */
    s32 cursor;             /* 0x10 */
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 pad1a;
    s32 digits[3];          /* 0x1C */
    u16 unk28;
    u16 unk2a;
    u8 pad2c[0xa4];
    u16 unkD0[5];
    s16 unkDA;
    s16 unkDC;
    s16 unkDE;
    u16 unkE0;
    u16 flags;              /* 0xE2 */
    s16 unkE4;
    u16 padE6;
    u8 lines[5][0x28];      /* 0xE8 */
    u8 pad1b0[4];
} Slot020688C0;

extern Slot020688C0 g_arm9_0217F258[];

void sub_0201A154(void *, s32, s32);
Window020688C0 *sub_0204fbdc(u8);
s32 sub_0207aaa8(u16, s32, s32, u16, u16);
void sub_0207c078(s32, s16, s32);
void sub_0207d298(s32, u16);
s32 sub_0207a944(u16, s32, s32, u16, u16);
void sub_0207c034(s32, s16, s32);
void sub_0207d260(s32, u16);
void sub_020745b4(Slot020688C0 *);

void func_arm9_020688C0(s16 idx, Config020688C0 *src)
{
    Slot020688C0 *p = &g_arm9_0217F258[idx];
    Window020688C0 *o;
    s32 i;

    if (p->state & 1) {
        return;
    }
    p->window = src->window;
    p->state = 3;
    p->x = src->x;
    p->y = src->y;
    p->unk8 = src->unk8;
    p->unk14 = src->frameAnim;
    p->unk16 = src->cursorAnim;
    p->unk18 = src->cursorAnim;
    p->unk28 = src->digitAnim;
    p->unk2a = src->unk14;
    for (i = 0; i < 5; i++) {
        p->unkD0[i] = src->unk16[i];
    }
    p->unkDA = src->unk20;
    p->unkDC = src->unk22;
    p->unkDE = src->unk24;
    p->unkE0 = src->unk26;
    p->flags = src->flags | 8;
    p->unkE4 = 0x58;
    sub_0201A154(p->lines[0], 0, 0x28);
    sub_0201A154(p->lines[1], 0, 0x28);
    sub_0201A154(p->lines[2], 0, 0x28);
    sub_0201A154(p->lines[3], 0, 0x28);
    sub_0201A154(p->lines[4], 0, 0x28);

    o = sub_0204fbdc(p->window);
    if (p->flags & 1) {
        p->frame = sub_0207aaa8(0x1f3, (s16)((o->x + p->x) << 3), (s16)((o->y + p->y) << 3), src->frameAnim, 0);
        sub_0207c078(p->frame, 1, -1);
        sub_0207d298(p->frame, p->unkDA);
        p->cursor = sub_0207aaa8(0x1ed, 0x3e7, 0x3e7, src->cursorAnim, 0);
        p->digits[0] = sub_0207aaa8(0x1f4, ((o->x + (p->x + 6)) << 3) + 2, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[1] = sub_0207aaa8(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x10, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[2] = sub_0207aaa8(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x1e, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        sub_0207d298(p->digits[0], p->unkDA);
        sub_0207d298(p->digits[1], p->unkDA);
        sub_0207d298(p->digits[2], p->unkDA);
    } else {
        p->frame = sub_0207a944(0x1f3, (o->x + p->x) << 3, (o->y + p->y) << 3, src->frameAnim, 0);
        sub_0207c034(p->frame, 1, -1);
        sub_0207d260(p->frame, p->unkDA);
        p->cursor = sub_0207a944(0x1ed, 0x3e7, 0x3e7, src->cursorAnim, 0);
        p->digits[0] = sub_0207a944(0x1f4, ((o->x + (p->x + 6)) << 3) + 2, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[1] = sub_0207a944(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x10, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        p->digits[2] = sub_0207a944(0x1f4, ((o->x + (p->x + 6)) << 3) + 0x1e, (o->y + (p->y + 0xa)) << 3, src->digitAnim, 0);
        sub_0207d260(p->digits[0], p->unkDA);
        sub_0207d260(p->digits[1], p->unkDA);
        sub_0207d260(p->digits[2], p->unkDA);
    }
    sub_020745b4(p);
}
