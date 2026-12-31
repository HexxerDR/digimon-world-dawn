#include "types.h"

typedef struct SpriteId021FC7D0 {
    u16 cell;
    u16 palette;
    u16 bank;
    u16 screen;
    u16 anim;
} SpriteId021FC7D0;

typedef struct Cell021FC7D0 {
    u8 pad0[8];
    s32 size;
} Cell021FC7D0;

typedef struct Anim021FC7D0 {
    u16 tileBytes;
    u16 kind;
    s16 unk4;
    s16 unk6;
    s16 unk8;
    s16 unkA;
    u8 frames[1];           /* 0x0C */
} Anim021FC7D0;

typedef struct Bank021FC7D0 {
    u8 data[0x54];
} Bank021FC7D0;

typedef struct SpawnPoint021FC7D0 {
    u16 x;
    u16 y;
} SpawnPoint021FC7D0;

typedef struct Actor021FC7D0 {
    u16 unk0;
    u16 x;                  /* 0x02 */
    u16 unk4;
    u16 y;                  /* 0x06 */
    u8 pad8[0x10];
    s16 unk18;
    s16 unk1a;
    s16 unk1c;
    s16 unk1e;
    u16 id;                 /* 0x20 */
    u16 slot;               /* 0x22 */
    u16 spawn;              /* 0x24 */
    u16 pad26;
    u32 flags;              /* 0x28 */
    u16 unk2c;
    s16 unk2e;
    u16 unk30;
    u16 unk32;
    u16 unk34;
    u16 tile;               /* 0x36 */
    u16 unk38;
    u16 unk3a;
    s16 unk3c;
    u16 unk3e;
    u16 sizeCode;           /* 0x40 */
    u16 sprite;             /* 0x42 */
    Cell021FC7D0 *cell;     /* 0x44 */
    u32 palette;            /* 0x48 */
    Bank021FC7D0 *bank;     /* 0x4C */
    u32 unk50;
    Anim021FC7D0 *anim;     /* 0x54 */
    u8 *frames;             /* 0x58 */
    u32 screen;             /* 0x5C */
    u8 unk60;
    u8 pad61[3];
} Actor021FC7D0;

typedef struct Sprite021FC7D0 {
    u8 pad0[0x1c];
    u8 unk1c;
    u8 unk1d;
} Sprite021FC7D0;

extern Actor021FC7D0 data_0221AC18[];
extern Actor021FC7D0 data_0221AA24[];
extern u8 data_022074C4[];
extern SpriteId021FC7D0 data_02200ACC[];
extern SpawnPoint021FC7D0 *data_0218A98C;
extern SpawnPoint021FC7D0 *data_0218A90C;
extern Anim021FC7D0 *data_0221C7FC[];
extern Cell021FC7D0 *data_0221E1EC[];
extern u32 data_0221DB70[];
extern Bank021FC7D0 data_0221E868[];
extern u32 data_0221BB04[];
extern u32 data_0221CE78[];

void sub_021fd258(s32, s32);
void sub_021fed78(u8 *, s32);
void sub_021fd394(s32);
void sub_021fd414(s32);
void sub_021fd478(s32);
void sub_021fd590(s32, s32, s32);
void sub_021fee0c(void);
u16 sub_021fe7c8(s32);
u16 sub_021fe808(s32);
void sub_0207a6a4(s32, s32, s32, s32, s32, s32);
void sub_0207a7f0(s32, s32, s32, s32, s32, s32);
Sprite021FC7D0 *sub_0207c2f4(u16);
Sprite021FC7D0 *sub_0207c338(u16);
u16 sub_021fda1c(Actor021FC7D0 *);

void func_ov01_021FC7D0(s32 id, s32 x, s32 y, s32 variant, u32 slot, s32 spawn, u8 fixed, u8 sprite, s32 sub)
{
    Actor021FC7D0 *e;
    Sprite021FC7D0 *spr;

    if (slot >= 5) {
        return;
    }
    if (sub != 0) {
        e = &data_0221AC18[slot];
    } else {
        e = &data_0221AA24[slot];
    }

    if (!(e->flags & 1) || e->id != id) {
        if (sub == 0) {
            sub_021fd258(slot, 0);
        } else {
            sub_021fd258(slot, 0x40);
        }
        e->id = id;
        e->unk32 = 0;
        e->flags |= 0x11;
        sub_021fed78(data_022074C4, id * 5);
        sub_021fd394(id);
        sub_021fd414(id);
        sub_021fd478(id);
        if (sub == 0) {
            sub_021fd590(id, variant, 0);
            sub_021fee0c();
            e->tile = sub_021fe7c8((data_0221C7FC[data_02200ACC[e->id].anim]->tileBytes << 15) >> 16);
            if (e->tile == 0xffff) {
                sub_021fd258(slot, 0);
                return;
            }
        } else {
            sub_021fd590(id, variant, 0x40);
            sub_021fee0c();
            e->tile = sub_021fe808((data_0221C7FC[data_02200ACC[e->id].anim]->tileBytes << 15) >> 16);
            if (e->tile == 0xffff) {
                sub_021fd258(slot, 0x40);
                return;
            }
        }
    }

    e->slot = slot;
    e->unk3a = 2;
    if (x == -1 && y == -1) {
        if (data_0218A98C != 0) {
            e->x = data_0218A98C[spawn].x;
            e->y = data_0218A98C[spawn].y - 0x60;
        } else if (data_0218A90C != 0) {
            e->x = data_0218A90C[spawn].x;
            e->y = data_0218A90C[spawn].y - 0x60;
        } else {
            e->x = 0;
            e->y = 0;
        }
    } else if (y == -1) {
        if (data_0218A98C != 0) {
            e->x = x;
            e->y = data_0218A98C[spawn].y - 0x60;
        } else if (data_0218A90C != 0) {
            e->x = x;
            e->y = data_0218A90C[spawn].y - 0x60;
        } else {
            e->x = x;
            e->y = 0;
        }
    } else if (x == -1) {
        if (data_0218A98C != 0) {
            e->x = data_0218A98C[spawn].x;
            e->y = y;
        } else if (data_0218A90C != 0) {
            e->x = data_0218A90C[spawn].x;
            e->y = y;
        } else {
            e->x = 0;
            e->y = y;
        }
    } else {
        e->x = x;
        e->y = y - 0x60;
    }

    if (fixed != 0) {
        e->unk30 = 0;
    } else {
        e->unk30 = slot * 3;
    }
    e->unk3e = 0;
    e->unk3c = -1;
    e->unk60 = 0;
    e->cell = data_0221E1EC[data_02200ACC[e->id].cell];
    e->anim = data_0221C7FC[data_02200ACC[e->id].anim];
    e->frames = e->anim->frames;
    e->unk18 = e->anim->unk4;
    e->unk1a = e->anim->unk6;
    e->unk1c = e->anim->unk8;
    e->unk1e = e->anim->unkA;
    e->spawn = spawn;
    e->palette = data_0221DB70[data_02200ACC[e->id].palette];
    e->screen = data_0221BB04[data_02200ACC[e->id].screen];
    e->bank = &data_0221E868[data_02200ACC[e->id].bank];
    e->unk50 = data_0221CE78[data_02200ACC[e->id].bank];

    switch (e->cell->size) {
    case 0x10:
        e->sizeCode = 0x20;
        break;
    case 0x100010:
        e->sizeCode = 0x40;
        break;
    case 0x200010:
        e->sizeCode = 0x80;
        break;
    case 0x300010:
        e->sizeCode = 0x100;
        break;
    }

    e->sprite = 0xffff;
    if (sprite != 0) {
        e->sprite = 0x7f - slot;
        if (sub == 0) {
            sub_0207a6a4(e->anim->kind, 0, 0, 0xf, 0, e->sprite);
            spr = sub_0207c2f4(e->sprite);
        } else {
            sub_0207a7f0(e->anim->kind, 0, 0, 0xf, 0, e->sprite);
            spr = sub_0207c338(e->sprite);
        }
        spr->unk1c = 2;
        spr->unk1d = 9;
    }
    e->unk2c = sub_021fda1c(e);
    e->unk2e = -1;
    e->unk34 = 0;
    e->unk38 = variant;
}
