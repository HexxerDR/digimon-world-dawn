/* Overlay 2, file 0224D8F8, made from src\ov02\func_<ADDR>.c: 31 functions 0x0224D8F8-0x02250650.
 * .data 0x0225538C (0x190), .bss 0x0225ED18 (0x1324). Needs -ipa file: 0224EF10 loads 0x0225ED18 and 0x0225EF18 as
 * bases of fields of the layer at 0x0225ED20, beside 0x0225ED20 itself. */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_args.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/ov02.h"

typedef struct TextTemplate {
    s16 x;       /* 0x00 */
    s16 y;       /* 0x02 */
    u32 unk4;    /* 0x04 */
    u16 unk8;    /* 0x08 */
    u8 unkA[4];
    u16 unkE;    /* 0x0E */
    u16 unk10;   /* 0x10 */
    u8 unk12[4];
    s16 unk16;   /* 0x16 */
    s16 unk18;   /* 0x18 */
    u8 unk1A[6];
    u32 unk20;   /* 0x20 */
    u32 unk24;   /* 0x24 */
    s32 unk28;   /* 0x28: read by nothing */
} TextTemplate;
/* Snapshot of up to 3 party Digimon (written to work->unk78). */
typedef struct PartySnapshot {
    s32 uids[5];               /* 0x000 */
    DigimonData party[3];     /* 0x014 */
    u16 equip0[3];             /* 0x440 */
    u16 equip1[3];             /* 0x446 */
    u16 equip2[3];             /* 0x44C */
} PartySnapshot;
/* Work area of the task 0224DCD8 (made by 0224D938), handed to its handlers 0224DEA8-02250420. */
typedef struct BattleTaskWork {
    u8 unk0[0x1C - 0x0];
    u8 state;               /* 0x1C */
    u8 substate;            /* 0x1D */
    u8 unk1E[0x20 - 0x1E];
    u8 unk20;               /* 0x20: 1 or 2 at the end, goes to 0225ED19 */
    u8 unk21;               /* 0x21 */
    u8 unk22;               /* 0x22 */
    u8 unk23;               /* 0x23 */
    s32 unk24;              /* 0x24 */
    u8 unk28;               /* 0x28 */
    u8 unk29;               /* 0x29 */
    u8 unk2A[2];
    s32 unk2C;              /* 0x2C */
    u8 unk30[4];
    s32 unk34;              /* 0x34 */
    u8 unk38[4];
    u8 unk3C;               /* 0x3C */
    u8 unk3D;               /* 0x3D */
    s16 unk3E;              /* 0x3E */
    s32 unk40;              /* 0x40 */
    u8 cursor;              /* 0x44 */
    u8 unk45;               /* 0x45: count, 0xFF = off */
    u8 unk46;               /* 0x46 */
    u8 fade;                /* 0x47: bit 7 = direction */
    s32 unk48[10];          /* 0x48 */
    void *unk70;            /* 0x70 */
    void *unk74;            /* 0x74 */
    PartySnapshot *unk78;   /* 0x78 */
    PartySnapshot *unk7C;   /* 0x7C */
    u8 *unk80;              /* 0x80 */
    u8 *unk84;              /* 0x84 */
    s32 timer;              /* 0x88 */
} BattleTaskWork;
/* Work area of the task 0224DB88 (made by 0224D8F8) */
typedef struct Work0224DB88 {
    u8 unk0[0x1C];
    u8 state;      /* 0x1C */
    u8 result;     /* 0x1D */
    u8 unk1E[2];
    s32 timer;     /* 0x20 */
} Work0224DB88;
/* Parts of a loaded layer. The same object as the shared BattleLayer, with the types that this file needs. */
typedef struct ResImage {
    u16 w;              /* pixels */
    u16 h;
    u8 pad4[8];
    u8 data[4];         /* 0x0C: the data starts here */
} ResImage;
typedef struct ResPalette {
    u8 pad0[0xC];
    void *data;         /* 0x0C */
} ResPalette;
typedef struct Layer {
    void *handle;       /* 0x000 */
    u8 pad4[8];
    ResPalette *chars;  /* 0x00C */
    void *unk10;        /* 0x010 */
    ResImage *image;    /* 0x014 */
    u8 pad18[0x218 - 0x18];
    u16 unk218;         /* 0x218: result of 0204A32C / 0204A368 */
    u8 pad21A[2];
} Layer;                /* 0x21C */
typedef struct LayerSlot {
    u8 active;          /* 0x000 */
    u8 bg;              /* 0x001 */
    u8 pad2[2];
    Layer layer;        /* 0x004 */
} LayerSlot;            /* 0x220 */
typedef struct LayerInit {
    u8 bg;              /* 0x00 */
    u8 pad1[3];
    s32 resId;          /* 0x04 */
    s16 x;              /* 0x08 */
    s16 y;              /* 0x0A */
} LayerInit;            /* 0x0C */
typedef struct Equip {
    u8 unk0[4];
    u16 id;             /* 0x04 */
} Equip;
/* Parameter block of 02069768 */
typedef struct Params0224F07C {
    u8 unk0;
    u16 unk2;
    u16 unk4;
    u16 unk6;
    u16 unk8;
    void *unkC;
    u16 unk10;
    u16 unk12;
    u16 unk14;
    u16 unk16;
    u16 unk18;
    u16 unk1A;
    u16 unk1C;
    u16 unk1E;
    u16 unk20;
    u16 unk22;
    u16 unk24;
    u16 unk26;
    u16 unk28;
    u16 unk2A;
    u8 unk2C;
} Params0224F07C;
/* Parameter block of 0204A3A4 / 0204A3D0 (BG window setup?). */
typedef struct WindowParams {
    u8 unk0;
    u16 unk2;
    u16 unk4;
    u16 x;          /* 0x06 */
    u16 y;          /* 0x08 */
    u16 unkA;
    u16 unkC;
    u16 w;          /* 0x0E */
    u16 h;          /* 0x10 */
    void *data;     /* 0x14 */
    u16 unk18;
    u16 unk1A;
} WindowParams;
void func_ov02_0224DB88(void);
void func_ov02_0224DCC8(s32 unused, s32 v);
/* Battle result UI task (0x0224DCD8) and its per-state handlers. */
void func_ov02_0224DCD8(void);
s32 func_ov02_0224DEA8(BattleTaskWork *work);
void func_ov02_0224DF1C(BattleTaskWork *work);
void func_ov02_0224DFCC(BattleTaskWork *work);
void func_ov02_0224E72C(BattleTaskWork *work);
void func_ov02_0224E8CC(BattleTaskWork *work);
void func_ov02_0224F07C(BattleTaskWork *work);
void func_ov02_0224F264(BattleTaskWork *work);
void func_ov02_0224F3C4(BattleTaskWork *work);
void func_ov02_0224F444(BattleTaskWork *work);
void func_ov02_0224F4EC(BattleTaskWork *work);
void func_ov02_0224F7BC(BattleTaskWork *work);
void func_ov02_0224FD80(BattleTaskWork *work);
void func_ov02_0224FEC4(BattleTaskWork *work);
void func_ov02_022500A0(BattleTaskWork *work);
void func_ov02_02250120(BattleTaskWork *work);
void func_ov02_022501C8(BattleTaskWork *work);
void func_ov02_02250420(BattleTaskWork *work);
void func_ov02_0224DF88(TextTemplate *src, TextObj *dst);
BOOL func_ov02_0224E8B8(BattleTaskWork *p);
void func_ov02_0224ED4C(BattleTaskWork *work);
void func_ov02_0224EF10(u8 n);
void func_ov02_0224F038(void);
void func_ov02_0224F2C4(BattleTaskWork *work);
u8 func_ov02_02250634(void);

static inline void *Alloc0224D938(s32 size, s32 align) {
    void *p;
    u32 v;
    p = sub_020c6d68(g_0218EA0C, size, align);
    if (p != 0) {
        sub_020807b4();
    }
    if (sub_0202a5f4() != 0) {
        v = sub_020807f4();
        if (v <= g_0218EA10) {
            v = g_0218EA10;
        }
        g_0218EA10 = v;
    }
    return p;
}

/* .data, sorted by size */
u8 data_ov02_0225538C = 20; /* frames until the next exchange */
Quad16 data_ov02_02255396[1] = { { 16, 168, 111, 183 } }; /* touch areas: left, top, right, bottom */
Quad16 data_ov02_0225538E[1] = { { 16, 168, 111, 183 } };
LayerInit data_ov02_022553D0[2] = { { 3, { 0 }, 197, 0, 0 }, { 1, { 0 }, 195, 0, 0 } };
LayerInit data_ov02_022553B8[2] = { { 3, { 0 }, 197, 0, 0 }, { 2, { 0 }, 191, 0, 0 } };
LayerInit data_ov02_022553A0[2] = { { 3, { 0 }, 189, 0, 0 }, { 1, { 0 }, 193, 0, 0 } };
Quad16 data_ov02_022553E8[4] = {
    { 64, 16, 191, 47 }, { 64, 48, 191, 79 }, { 64, 80, 191, 111 }, { 64, 112, 191, 143 },
};
LayerInit data_ov02_02255408[3] = { { 3, { 0 }, 189, 0, 0 }, { 2, { 0 }, 191, 0, 0 }, { 2, { 0 }, 0, 0, 6 } };
TextTemplate data_ov02_0225542C = {
    10, 2, 129, 0, { 12, 0, 0, 0 }, 0xFFFF, 2, { 0 }, 20, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
TextTemplate data_ov02_02255458 = {
    7, 13, 133, 0, { 12, 0, 0, 0 }, 100, 2, { 0 }, 18, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
TextTemplate data_ov02_02255484 = {
    10, 2, 129, 0, { 12, 0, 0, 0 }, 0xFFFF, 2, { 0 }, 20, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
TextTemplate data_ov02_022554B0 = {
    7, 13, 133, 0, { 12, 0, 0, 0 }, 100, 2, { 0 }, 18, 4, { 0 }, 0xFFFFFFFF, 0xFFFFFFFF, 0,
};
Quad16 data_ov02_022554DC[8] = {
    { 8, 48, 55, 95 }, { 56, 48, 103, 95 }, { 104, 48, 151, 95 }, { 152, 48, 199, 95 },
    { 200, 48, 247, 95 }, { 104, 96, 151, 143 }, { 152, 96, 199, 143 }, { 200, 96, 247, 143 },
};

/* .bss: the compiler lays it out from the last definition to the first */
LayerSlot data_ov02_0225F7BC[4];
LayerSlot data_ov02_0225EF3C[4];
Layer data_ov02_0225ED20;
s32 data_ov02_0225ED1C; /* kind of the message received, set by 0224DCC8 */
u8 data_ov02_0225ED19; /* result of the task 0224DCD8: 1 or 2 */
u8 data_ov02_0225ED18; /* result of the task 0224DB88: 1 or 2 */

/* 0x0224D8F8 */
void func_ov02_0224D8F8(void) {
    Work0224DB88 *work = sub_02082320(func_ov02_0224DB88, 0x118);
    work->state = 0;
    work->result = 0;
    data_ov02_0225ED18 = 0;
}

/* 0x0224D928 */
u8 func_ov02_0224D928(void)
{
    return data_ov02_0225ED18;
}

/* 0x0224D938 */
void func_ov02_0224D938(void) {
    BattleTaskWork *work = sub_02082320(func_ov02_0224DCD8, 0x118);
    work->state = 0;
    work->substate = 0;
    work->unk21 = 0;
    work->unk22 = 0;
    work->unk23 = 0;
    work->unk28 = 0;
    work->unk70 = Alloc0224D938(2, 4);
    work->unk74 = Alloc0224D938(2, 4);
    work->unk78 = Alloc0224D938(0x454, 4);
    work->unk7C = Alloc0224D938(0x454, 4);
    work->unk80 = Alloc0224D938(1, 4);
    work->unk84 = Alloc0224D938(1, 4);
    sub_0204e82c(0, 1);
    data_ov02_0225ED19 = 0;
    sub_020d9a9c(func_ov02_0224DCC8);
    data_ov02_0225ED1C = 0;
}

/* 0x0224DB78 */
u8 func_ov02_0224DB78(void)
{
    return data_ov02_0225ED19;
}

/* 0x0224DB88 */
/* 0x0224DB88: task created by 0x0224D8F8; waits on 0205B320's status and stores the result in
   data_ov02_0225ED18 before destroying itself. */
void func_ov02_0224DB88(void) {
    Work0224DB88 *work = sub_0208245c();
    s32 status = sub_0205b320();
    switch (work->state) {
    case 0:
        sub_0204becc(0x10);
        work->state = 1;
        break;
    case 1:
        sub_0205b30c(3);
        work->state = 2;
        break;
    case 2:
        if (status == 3) {
            sub_0205b328();
            work->result = 2;
            work->state = 4;
        } else if (status == 2) {
            sub_0205b328();
            work->result = 2;
            work->state = 4;
        } else if (sub_0205b310()) {
            work->timer = 5;
            work->state++;
        }
        break;
    case 3:
        if (work->timer > 0) {
            work->timer--;
            break;
        }
        if (status == 3) {
            sub_0205b328();
            work->result = 2;
            work->state = 4;
        }
        work->result = 1;
        work->state++;
        break;
    case 4:
        work->state++;
        break;
    case 5:
        data_ov02_0225ED18 = work->result;
        sub_020823d8(work);
        work->state++;
        break;
    }
}

/* 0x0224DCC8 */
void func_ov02_0224DCC8(s32 unused, s32 v)
{
    data_ov02_0225ED1C = v;
}

/* 0x0224DCD8: battle result UI task main. */
void func_ov02_0224DCD8(void) {
    BattleTaskWork *work = sub_0208245c();
    u32 input;
    if (work->unk28 == 0 && (input = sub_020d99ec()) != 0) {
        if (input & 1) {
            sub_020d9a2c();
        }
        if (work->state == 2 || work->state == 3) {
            work->unk28 = 2;
            work->state = 4;
            work->substate = 2;
        } else if (work->state == 8 || work->state == 9) {
            work->unk28 = 2;
            work->state = 10;
            work->substate = 2;
        }
    }
    work->unk24 = func_ov02_0224DEA8(work);
    data_ov02_0225ED1C = 0;
    switch (work->state) {
    case 0:
        if (sub_020d9a74()) {
            func_ov02_0224DFCC(work);
            data_ov02_0225538C = 0;
        }
        break;
    case 1:
        func_ov02_0224E72C(work);
        break;
    case 2:
        func_ov02_0224E8CC(work);
        break;
    case 3:
        func_ov02_0224F3C4(work);
        break;
    case 4:
        func_ov02_0224F444(work);
        break;
    case 5:
        func_ov02_0224F4EC(work);
        break;
    case 6:
        func_ov02_0224F7BC(work);
        break;
    case 7:
        func_ov02_0224FD80(work);
        break;
    case 8:
        func_ov02_0224FEC4(work);
        break;
    case 9:
        func_ov02_022500A0(work);
        break;
    case 10:
        func_ov02_02250120(work);
        break;
    case 11:
        func_ov02_022501C8(work);
        break;
    case 12:
        func_ov02_02250420(work);
        sub_020823d8(sub_0208245c());
        break;
    }
    if (work->state <= 5) {
        func_ov02_0224F07C(work);
    }
    if (work->state <= 5) {
        sub_020592d4();
    }
    sub_02058908();
    func_ov02_0224DF1C(work);
}

/* 0x0224DEA8 */
s32 func_ov02_0224DEA8(BattleTaskWork *p) {
    switch (data_ov02_0225ED1C) {
    case 1:
        break;
    case 2:
        sub_020075bc(sub_020d9aa8(), p->unk7C, 0x454);
        p->unk22 = 1;
        break;
    case 3:
        sub_020075bc(sub_020d9aa8(), p->unk84, 1);
        p->unk22 = 2;
        break;
    }
    return data_ov02_0225ED1C;
}

/* 0x0224DF1C */
void func_ov02_0224DF1C(BattleTaskWork *p) {
    if (sub_020d9a90() != 0) {
        return;
    }
    if (p->unk21 == 0) {
        return;
    }
    if (p->unk21 == 1) {
        sub_020d9a84(p->unk78, 0x454, 2);
        p->unk21 = 0;
    } else if (p->unk21 == 2) {
        sub_020d9a84(p->unk80, 1, 3);
        p->unk21 = 0;
    }
}

/* 0x0224DF88 */
/* Builds a text object from a template. */
void func_ov02_0224DF88(TextTemplate *src, TextObj *dst) {
    dst->unk4 = src->unk8;
    dst->unkA = src->unkE;
    dst->unkC = src->unk10;
    dst->unk12 = src->unk16;
    dst->unk14 = src->unk18;
    dst->unk1C = src->unk20;
    dst->unk20 = src->unk24;
    dst->unk0 = src->unk4;
}

/* 0x0224DFCC */
/* UI task init: substate 0 loads the two screens, substate 1 fills the unit list. */
void func_ov02_0224DFCC(BattleTaskWork *work)
{
    s32 k;
    u32 size;
    u32 pos;
    LayerInit *entry;
    LayerSlot *slot;
    u32 i;
    Layer *layer;
    LayerInit *entry2;
    LayerSlot *slot2;
    u32 i2;
    u32 pos2;
    u32 size2;
    Layer *layer2;
    u8 count;
    s32 *party;
    DigimonData *mon;
    WindowParams wp;
    TextObj obj;

    switch (work->substate) {
    case 0:
        sub_0202eb88(0);
        sub_02049cf0(0x1f);
        sub_02049d40(0x1f);
        sub_021fc2a8();
        sub_021fc63c(-1, 0);
        sub_0204b64c(0, 0, 0);
        sub_0204b64c(1, 0, 0);
        sub_0204b64c(2, 0, 0);
        sub_0204b64c(3, 0, 0);
        sub_0204b62c(0, 0, 0);
        sub_0204b62c(1, 0, 0);
        sub_0204b62c(2, 0, 0);
        sub_0204b62c(3, 0, 0);
        sub_02049d94(0, 1, 2, 3);
        sub_02049e24(0, 2, 1, 3);
        sub_0204edbc(2, 1, 0xa);
        sub_0204edbc(1, 2, 0x10);
        sub_0204edbc(4, 3, 0x10);
        sub_0204edbc(5, 4, 0x10);
        sub_0204ef08(2, 5, 0xc);
        sub_0204ef08(1, 6, 0xe);
        sub_0204ef08(4, 7, 0xe);
        sub_0204ef08(5, 8, 0xe);
        sub_0204ef08(1, 9, 0x10);
        sub_0204ef08(4, 0xa, 0x10);
        sub_0204ef08(5, 0xb, 0x10);
        sub_0205967c();
        sub_02058b74();
        sub_0204e848(0, 1);

        for (k = 0; k < 4; k++) {
            data_ov02_0225EF3C[k].active = 0;
            data_ov02_0225F7BC[k].active = 0;
        }

        pos = 0;
        entry = data_ov02_02255408;
        slot = data_ov02_0225EF3C;
        for (i = 0; i < 3; i++) {
            layer = &slot->layer;
            slot->bg = entry->bg;
            func_ov02_02228CD0(entry->resId, layer);
            layer->unk218 = sub_0204a32c(slot->bg, -1, layer->unk10);
            size = sub_0207e2e4(layer->handle, layer->chars) >> 1;
            sub_0204cba0((u16)pos, (u16)size, layer->chars->data);
            wp.unk0 = slot->bg;
            wp.unk2 = layer->unk218;
            wp.unk4 = pos / 16;
            wp.x = entry->x;
            wp.y = entry->y;
            wp.unkA = 0;
            wp.unkC = 0;
            wp.w = layer->image->w / 8;
            if (entry->resId == 0) {
                wp.h = 6;
            } else {
                wp.h = layer->image->h / 8;
            }
            wp.data = layer->image->data;
            wp.unk18 = layer->image->w / 8;
            wp.unk1A = layer->image->h / 8;
            sub_0204a3a4(&wp);
            sub_0204b62c(slot->bg, 0, 0);
            slot->active = 1;
            pos += size;
            entry++;
            slot++;
        }
        work->unk2C = sub_0204d180(2, 0xe, 6, 1, 0x2710);
        func_ov02_02228CD0(2, &data_ov02_0225ED20);

        pos2 = 0x40;
        entry2 = data_ov02_022553A0;
        slot2 = data_ov02_0225F7BC;
        for (i2 = 0; i2 < 2; i2++) {
            layer2 = &slot2->layer;
            slot2->bg = entry2->bg;
            func_ov02_02228CD0(entry2->resId, layer2);
            layer2->unk218 = sub_0204a368(slot2->bg, -1, layer2->unk10);
            size2 = sub_0207e2e4(layer2->handle, layer2->chars) >> 1;
            sub_0204cbb4((u16)pos2, (u16)size2, layer2->chars->data);
            wp.unk0 = slot2->bg;
            wp.unk2 = layer2->unk218;
            wp.unk4 = pos2 / 16;
            wp.x = entry2->x;
            wp.y = entry2->y;
            wp.unkA = 0;
            wp.unkC = 0;
            wp.w = layer2->image->w / 8;
            wp.h = layer2->image->h / 8;
            wp.data = layer2->image->data;
            wp.unk18 = layer2->image->w / 8;
            wp.unk1A = layer2->image->h / 8;
            sub_0204a3d0(&wp);
            sub_0204b64c(entry2->bg, 0, 0);
            slot2->active = 1;
            pos2 += size2;
            entry2++;
            slot2++;
        }
        sub_0204c19c();
        sub_0204c1b4();
        sub_02067828();
        sub_0206871c(0, 0);
        work->unk29 = (u8)sub_020687d0(0, 1, 1, 8);
        work->unk34 = sub_0204d1b0(0x42, 0xe, 6, 1, 0x2710);

        sub_02058b9c(0x1eb, 0, 8, 0xf, 0, 0x80);
        sub_02058eb8(0x80);
        sub_02058b9c(0x1f1, 0x18, 0x90, 3, 0, 0);
        sub_02058eb8(0);
        sub_02059024(0, 1);
        sub_02058b9c(0x21c, 0x10, 0xa8, 0xd, 0, 1);
        sub_02058eb8(1);
        sub_02059024(1, 1);
        sub_02058b9c(0x179, 0xb8, 0x98, 0xe, 0, 2);
        sub_02058eb8(2);
        sub_02059024(2, 1);
        sub_0203d354(0);

        func_ov02_0224DF88(&data_ov02_02255484, &obj);
        sub_02051330(&obj);
        sub_02052a0c(&obj, sub_0203d40c(0x3e), 0, 0x270f);
        sub_02052474(data_ov02_02255484.x, data_ov02_02255484.y, &obj);
        sub_02051bc4(&obj);

        sub_02002860(REG_BLDCNT_ADDR, 2, 0x1d, 0xa, 0xc);
        sub_0205b368(7, 0xf);
        work->substate++;
        break;
    case 1:
        party = sub_02032ea0();
        for (k = 0; k < 10; k++) {
            work->unk48[k] = *party++;
        }
        count = 0;
        for (k = 0, party = work->unk48; k < 10; k++) {
            if (*party != 0) {
                mon = sub_02032ae4(*party);
                sub_0205a238(count, mon->id, mon->hpMax, mon->mpMax);
                sub_02059914(count);
                if (k < 5) {
                    sub_02059940(count, k * 0x30 + 8, 0x60);
                } else {
                    sub_02059940(count, (k - 5) * 0x30 + 0x68, 0x90);
                }
                sub_0205a1d4(count, 2);
                count++;
            }
            party++;
        }
        work->cursor = 0;
        func_ov02_0224EF10(0);
        work->unk3D = 0;
        if (work->unk48[work->cursor] != 0) {
            work->unk3C = 1;
        }
        work->unk45 = 0xff;
        sub_0204becc(0x1c);
        work->state = 1;
        work->substate = 0;
        break;
    }
}

/* 0x0224E72C */
void func_ov02_0224E72C(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        sub_0204c1cc();
        sub_0204c1e4();
        sub_02049c54(0x1F);
        sub_02049ca0(0x1F);
        work->timer = 30;
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x100, 0x800, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xA00, 0x800, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x100, 0x800, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xA00, 0x800, 0, 0, 4);
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        if (sub_0204cf24()) {
            return;
        }
        if (sub_0204cf34()) {
            return;
        }
        work->state = 2;
        work->substate = 0;
        break;
    }
}

/* 0x0224E8B8 */
BOOL func_ov02_0224E8B8(BattleTaskWork *p) {
    return p->unk3C == 0;
}

/* 0x0224E8CC */
void func_ov02_0224E8CC(BattleTaskWork *w) {
    s32 sel;
    s32 i;
    u8 prev;
    u8 cnt;
    s32 slot;
    s32 x;
    DigimonData *pd;
    s32 y;
    u8 ok;

    if (data_ov02_0225538C != 0) {
        data_ov02_0225538C--;
    }
    if (w->substate != 0) {
        goto end;
    }
    prev = w->cursor;
    sel = 0;
    if ((sub_02055d70(data_ov02_02255396, 1) >> 8) != 0xFF) {
        sel = 1;
    }
    if (sub_02080abc() & 1) {
        data_ov02_0225538C = 0;
        sel = 1;
    } else if (sub_02080abc() & 2) {
        data_ov02_0225538C = 0;
        sel = 2;
    } else if ((sub_02080abc() & 0x400) || sub_0202bf7c(2) != 0) {
        sel = 3;
    } else {
        u8 c = sub_02055d70(data_ov02_022554DC, 8);
        if (c != 0xFF) {
            w->cursor = c;
        }
        if (sub_02080abc() & 0x40) {
            if (w->cursor >= 5) {
                w->cursor -= 3;
            }
        }
        if (sub_02080abc() & 0x80) {
            if (w->cursor <= 2) {
                w->cursor = 5;
            } else if (w->cursor < 5) {
                w->cursor += 3;
            }
        }
        if ((sub_02080abc() & 0x20) && w->cursor != 0) {
            if (w->cursor == 5) {
                w->cursor = 1;
            } else {
                w->cursor--;
            }
        }
        if ((sub_02080abc() & 0x10) && w->cursor != 4 && w->cursor != 7) {
            w->cursor++;
        }
    }
    if (sel == 1 && func_ov02_0224E8B8(w) == 1) {
        sub_0204bfa4(1);
        func_ov02_0224F038();
        sub_02032f4c(&w->unk48[0]);
        func_ov02_0224ED4C(w);
        sub_0202c1a8(0xB4, 0, -1, 0xE, 0xF, 6);
        w->state = 3;
        w->substate = 0;
    } else if (sel == 2 && func_ov02_0224E8B8(w) == 1) {
    } else if (sel == 3 && func_ov02_0224E8B8(w) == 1) {
        if (data_ov02_0225538C != 0) {
            goto end;
        }
        data_ov02_0225538C = 0x14;
        sub_0204bfa4(1);
        if (w->unk46 == 0) {
            if (w->unk48[w->cursor] != 0) {
                w->unk46 = 1;
                w->unk45 = w->cursor;
                w->fade = 0;
            }
        } else {
            ok = 0;
            slot = w->unk48[w->cursor];
            if (slot == 0) {
                if (w->cursor < 5) {
                    cnt = 0;
                    for (i = 0; i < 5; i++) {
                        if (w->unk48[i] != 0) {
                            cnt++;
                        }
                    }
                    if (w->unk45 < 5 || cnt < 3) {
                        w->unk48[w->cursor] = w->unk48[w->unk45];
                        w->unk48[w->unk45] = 0;
                        ok = 1;
                    }
                }
            } else if (w->unk45 < 5 || (w->unk45 >= 5 && w->cursor < 5)) {
                w->unk48[w->cursor] = w->unk48[w->unk45];
                w->unk48[w->unk45] = slot;
                if (w->cursor != w->unk45) {
                    ok = 1;
                } else {
                    w->unk46 = 0;
                }
            }
            if (ok == 1) {
                cnt = 0;
                for (i = 0, y = 0, x = 8; i < 10; i++, x += 0x30, y += 0x30) {
                    if (w->unk48[i] != 0) {
                        pd = sub_02032ae4(w->unk48[i]);
                        sub_02059e38((s8)cnt);
                        sub_0205a238(cnt, pd->id, pd->hpMax, pd->mpMax);
                        sub_02059914(cnt);
                        if (i < 5) {
                            sub_02059940(cnt, x, 0x60);
                        } else {
                            sub_02059940(cnt, y - 0x88, 0x90);
                        }
                        sub_0205a1d4(cnt, 2);
                        cnt++;
                    }
                }
                w->unk46 = 0;
            }
        }
    } else if (prev != w->cursor) {
        sub_0204bfa4(0);
        func_ov02_0224F038();
        func_ov02_0224EF10(w->cursor);
    }
    if (w->unk3C == 0) {
        if (w->unk48[w->cursor] == 0) {
            func_ov02_0224F264(w);
        } else {
            pd = sub_02032ae4(w->unk48[w->cursor]);
            if (pd == NULL) {
                func_ov02_0224F264(w);
            } else if (w->unk40 != pd->species) {
                w->unk3C = 1;
            }
        }
    }
end:
    func_ov02_0224F2C4(w);
}

/* 0x0224ED4C */
void func_ov02_0224ED4C(BattleTaskWork *work) {
    DigimonData blank;
    s32 i;
    u8 n = 0;
    Equip *e;
    for (i = 0; i < 5; i++) {
        work->unk78->uids[i] = work->unk48[i];
        if (work->unk48[i] != 0) {
            sub_0201a0e8(&work->unk78->party[n], sub_02032ae4(work->unk48[i]), sizeof(DigimonData));
            e = sub_0205f190(work->unk48[i], 0);
            if (e != NULL) {
                work->unk78->equip0[n] = e->id;
            } else {
                work->unk78->equip0[n] = 0xFFFF;
            }
            e = sub_0205f190(work->unk48[i], 1);
            if (e != NULL) {
                work->unk78->equip1[n] = e->id;
            } else {
                work->unk78->equip1[n] = 0xFFFF;
            }
            e = sub_0205f190(work->unk48[i], 2);
            if (e != NULL) {
                work->unk78->equip2[n] = e->id;
            } else {
                work->unk78->equip2[n] = 0xFFFF;
            }
            n++;
        }
    }
    blank.id = 0;
    for (i = n; i < 3; i++) {
        sub_0201a0e8(&work->unk78->party[i], &blank, sizeof(DigimonData));
        work->unk78->equip0[i] = 0xFFFF;
        work->unk78->equip1[i] = 0xFFFF;
        work->unk78->equip2[i] = 0xFFFF;
    }
    work->unk21 = 1;
}

/* 0x0224EF10 */
/* Draws the cursor frame. The ROM reaches the picture through a pointer to the layer (its own literal 0x0225ED20 kept
   in r4 from +0x3c on, ldr r2, [r4, #0x14] at +0x80), the other fields directly. */
void func_ov02_0224EF10(u8 n) {
    Layer *layer;
    WindowParams w;
    u16 y;
    u32 v;
    sub_0204a8e0(1, 0, 5, 0x20, 0xE, 0);
    layer = &data_ov02_0225ED20;
    data_ov02_0225ED20.unk218 = sub_0204a32c(1, -1, data_ov02_0225ED20.unk10);
    v = sub_0207e2e4(data_ov02_0225ED20.handle, data_ov02_0225ED20.chars);
    sub_0204cba0(0x40, (u16)(v / 2), data_ov02_0225ED20.chars->data);

    w.unk0 = 1;
    w.unk2 = data_ov02_0225ED20.unk218;
    w.unk4 = 4;
    if (n < 5) {
        y = 5;
    } else {
        n -= 3;
        y = 11;
    }
    n = n * 6 + 1;
    w.x = n;
    w.y = y;
    w.unkA = 0;
    w.unkC = 0;
    w.w = 6;
    w.h = 8;
    w.data = layer->image->data;
    w.unk18 = layer->image->w / 8;
    w.unk1A = layer->image->h / 8;
    sub_0204a3a4(&w);
    sub_0204b62c(1, 0, 0);
}

/* 0x0224F038 */
void func_ov02_0224F038(void) {
    sub_0204a8e0(1, 0, 5, 0x20, 0xE, 0);
    sub_0204b934(1, data_ov02_0225ED20.unk218);
}

/* 0x0224F07C */
void func_ov02_0224F07C(BattleTaskWork *work) {
    DigimonData *d;
    Params0224F07C params;
    s32 species;
    s16 *pos;

    switch (work->unk3C) {
    case 1:
        work->unk3C = 2;
        return;
    case 2:
        d = sub_02032ae4(work->unk48[work->cursor]);
        if (d == NULL) {
            func_ov02_0224F264(work);
            work->unk3C = 0;
            return;
        }
        work->unk40 = d->species;
        if (work->unk3D == 0) {
            params.unk0 = work->unk29;
            params.unkC = d;
            params.unk2 = 1;
            params.unk4 = 5;
            params.unk6 = 1;
            params.unk8 = 1;
            params.unk10 = 0;
            params.unk12 = 1;
            params.unk14 = 2;
            params.unk16 = 3;
            params.unk18 = 0;
            params.unk1A = 0;
            params.unk1C = 0;
            params.unk1E = 0;
            params.unk20 = 0;
            params.unk22 = 1;
            params.unk24 = 0;
            params.unk26 = 100;
            params.unk28 = 2;
            params.unk2A = 3;
            params.unk2C = 1;
            sub_02069768(0, &params);
            work->unk3D = 1;
        } else {
            sub_0206a030(0, d);
            sub_021fd258(0, 0x40);
        }
        work->unk3C++;
        work->unk3E = 4;
        return;
    case 3:
        if (work->unk3E > 0) {
            work->unk3E--;
            return;
        }
        species = sub_020306dc(work->unk40);
        pos = sub_0208020c(species);
        sub_021fc7d0(species, (s16)(pos[1] + 0xC0), (s16)(pos[2] + pos[2] / 2 + 0xB8), 0, 0, 0, 0, 0, 0x40);
        sub_021fd8f4(0, 0x10, 0x40);
        sub_021fec18(0, 3, 0x40);
        work->unk3C = 0;
    }
}

/* 0x0224F264 */
void func_ov02_0224F264(BattleTaskWork *p) {
    sub_02069fc8(0);
    sub_02069dc8(0);
    sub_0204a984(0, 1, 8, 0xF, 0x10, 0);
    sub_021fd258(0, 0x40);
    p->unk3D = 0;
    p->unk40 = -1;
}

/* 0x0224F2C4 */
void func_ov02_0224F2C4(BattleTaskWork *work) {
    u8 count = work->unk45;
    s32 i;
    u8 n;
    u16 x;
    if (count == 0xFF) {
        return;
    }
    n = 0;
    for (i = 0; i < count; i++) {
        if (work->unk48[i] != 0) {
            n++;
        }
    }
    x = (n + 5) * 16 + 0x900;
    if (work->unk46 == 0) {
        work->unk45 = 0xFF;
        sub_0204c8ac((s16)x, 16, 0);
    } else {
        sub_0204c8ac((s16)x, 16, 14 - (work->fade & ~0x80) / 2);
    }
    sub_0204c1fc();
    if (work->fade & 0x80) {
        work->fade -= 2;
        if ((work->fade & ~0x80) == 0) {
            work->fade &= ~0x80;
        }
    } else {
        work->fade += 2;
        if (work->fade >= 0x20) {
            work->fade = 0x9C;
        }
    }
}

/* 0x0224F3C4 */
void func_ov02_0224F3C4(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        if (work->unk22 != 1) {
            return;
        }
        sub_0202cc2c(0xB5, -1, 2);
        work->timer = 0xB4;
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        sub_0202cb34();
        work->state = 5;
        work->substate = 0;
        break;
    }
}

/* 0x0224F444 */
void func_ov02_0224F444(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        sub_0202c1a8(0xB9, 0, -1, 0xE, 0xF, 6);
        work->substate++;
        break;
    case 1:
        if (sub_02080abc() & 1) {
            sub_0202cb34();
            work->substate++;
        }
        break;
    case 2:
        work->state = 5;
        work->substate = 0;
        break;
    }
}

/* 0x0224F4EC */
void func_ov02_0224F4EC(BattleTaskWork *work) {
    s32 k;
    LayerSlot *p;
    s32 i;
    Layer *l;
    LayerSlot *q;
    s32 j;
    Layer *l2;

    switch (work->substate) {
    case 0:
        work->timer = 30;
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
        work->substate++;
        return;
    case 1:
        work->timer--;
        if (work->timer > 0) {
            return;
        }
        if (sub_0204cf24() != 0) {
            return;
        }
        if (sub_0204cf34() != 0) {
            return;
        }
        sub_0204c19c();
        sub_0204c1b4();
        k = 0;
        do {
            sub_02059e38((s8)k);
            k++;
        } while (k < 6);
        sub_02059724();
        sub_02069fc8(0);
        sub_02069dc8(0);
        sub_020687a0();
        sub_02067c30();
        sub_0204f99c(work->unk29);
        sub_021fd070(0x40);
        sub_021fd194();
        func_ov02_02228D14(&data_ov02_0225ED20);
        i = 3;
        p = &data_ov02_0225F7BC[3];
        do {
            if (p->active == 1) {
                l = &p->layer;
                sub_0204b99c(p->bg, l->unk218);
                func_ov02_02228D14(l);
                sub_0204a984(p->bg, 0, 0, 0x20, 0x18, 0);
                p->active = 0;
            }
            p--;
            i--;
        } while (i >= 0);
        j = 3;
        q = &data_ov02_0225EF3C[3];
        do {
            if (q->active == 1) {
                l2 = &q->layer;
                sub_0204b934(q->bg, l2->unk218);
                func_ov02_02228D14(l2);
                sub_0204a8e0(q->bg, 0, 0, 0x20, 0x18, 0);
                q->active = 0;
            }
            q--;
            j--;
        } while (j >= 0);
        sub_02058dcc(0x80);
        sub_02058dcc(0);
        sub_02058dcc(1);
        sub_02058dcc(2);
        sub_0204d030(work->unk2C);
        sub_0204d044(work->unk34);
        sub_0204a984(0, 0, 0, 0x20, 0x20, 0);
        if (work->unk28 == 2) {
            work->unk20 = 2;
            work->state = 0xC;
            return;
        }
        work->state = 6;
        return;
    }
}

/* 0x0224F7BC */
void func_ov02_0224F7BC(BattleTaskWork *work)
{
    u32 i;
    u8 n;
    u32 size;
    u32 pos;
    LayerInit *entry;
    LayerSlot *slot;
    Layer *layer;
    LayerSlot *slot2;
    u32 pos2;
    u8 n2;
    u32 i2;
    LayerInit *entry2;
    u32 size2;
    Layer *layer2;
    WindowParams wp;
    TextObj obj;

    sub_0204b64c(0, 0, 0);
    sub_0204b64c(1, 0, 0);
    sub_0204b64c(2, 0, 0);
    sub_0204b64c(3, 0, 0);
    sub_0204b62c(0, 0, 0);
    sub_0204b62c(1, 0, 0);
    sub_0204b62c(2, 0, 0);
    sub_0204b62c(3, 0, 0);
    sub_02049d94(0, 1, 2, 3);
    sub_02049e24(0, 2, 1, 3);

    pos = 0;
    n = 0;
    slot = data_ov02_0225EF3C;
    for (i = 0; i < 2; i++) {
        if (slot->active == 0) {
            entry = &data_ov02_022553B8[n];
            layer = &slot->layer;
            slot->bg = entry->bg;
            func_ov02_02228CD0(entry->resId, layer);
            layer->unk218 = sub_0204a32c(slot->bg, -1, layer->unk10);
            size = sub_0207e2e4(layer->handle, layer->chars) >> 1;
            sub_0204cba0((u16)pos, (u16)size, layer->chars->data);
            wp.unk0 = slot->bg;
            wp.unk2 = layer->unk218;
            wp.unk4 = pos / 16;
            wp.x = entry->x;
            wp.y = entry->y;
            wp.unkA = 0;
            wp.unkC = 0;
            wp.w = layer->image->w / 8;
            wp.h = layer->image->h / 8;
            wp.data = layer->image->data;
            wp.unk18 = layer->image->w / 8;
            wp.unk1A = layer->image->h / 8;
            sub_0204a3a4(&wp);
            sub_0204b62c(slot->bg, 0, 0);
            slot->active = 1;
            n++;
            pos += size;
        }
        slot++;
    }
    work->unk2C = sub_0204d180(1, 0xc, 6, 1, 0x2710);

    pos2 = 0;
    n2 = 0;
    slot2 = data_ov02_0225F7BC;
    for (i2 = 0; i2 < 2; i2++) {
        if (slot2->active == 0) {
            entry2 = &data_ov02_022553D0[n2];
            layer2 = &slot2->layer;
            slot2->bg = entry2->bg;
            func_ov02_02228CD0(entry2->resId, layer2);
            layer2->unk218 = sub_0204a368(slot2->bg, -1, layer2->unk10);
            size2 = sub_0207e2e4(layer2->handle, layer2->chars) >> 1;
            sub_0204cbb4((u16)pos2, (u16)size2, layer2->chars->data);
            wp.unk0 = slot2->bg;
            wp.unk2 = layer2->unk218;
            wp.unk4 = pos2 / 16;
            wp.x = entry2->x;
            wp.y = entry2->y;
            wp.unkA = 0;
            wp.unkC = 0;
            wp.w = layer2->image->w / 8;
            wp.h = layer2->image->h / 8;
            wp.data = layer2->image->data;
            wp.unk18 = layer2->image->w / 8;
            wp.unk1A = layer2->image->h / 8;
            sub_0204a3d0(&wp);
            sub_0204b64c(slot2->bg, 0, 0);
            slot2->active = 1;
            n2++;
            pos2 += size2;
        }
        slot2++;
    }
    work->unk34 = sub_0204d1b0(1, 0xc, 6, 1, 0x2710);

    sub_02058b9c(0x1ec, 0, 8, 0xf, 0, 0x80);
    sub_02058eb8(0x80);
    work->cursor = 0;
    sub_02058b9c(0x21b, 0x40, 0x10, 3, 0, 3);
    sub_02058eb8(3);
    sub_020590cc(3, 1);
    sub_02059024(3, 1);
    sub_02058b9c(0x21b, 0x40, 0x30, 3, 0, 4);
    sub_02058eb8(4);
    sub_020590cc(4, 2);
    sub_02059024(4, 1);
    sub_02058b9c(0x21b, 0x40, 0x50, 3, 0, 5);
    sub_02058eb8(5);
    sub_020590cc(5, 4);
    sub_02059024(5, 1);
    sub_02058b9c(0x21b, 0x40, 0x70, 3, 0, 6);
    sub_02058eb8(6);
    sub_020590cc(6, 6);
    sub_02059024(6, 1);
    sub_02058b9c(0x21c, 0x10, 0xa8, 0xd, 0, 1);
    sub_02058eb8(1);
    sub_02059024(1, 1);
    sub_0203d354(0);

    func_ov02_0224DF88(&data_ov02_0225542C, &obj);
    sub_02051330(&obj);
    sub_02052a0c(&obj, sub_0203d40c(0x3f), 0, 0x270f);
    sub_02052474(data_ov02_0225542C.x, data_ov02_0225542C.y, &obj);
    sub_02051bc4(&obj);

    func_ov02_0224DF88(&data_ov02_02255458, &obj);
    sub_02051330(&obj);
    sub_02052a0c(&obj, sub_0203d40c(0x40), 0, 0x270f);
    sub_02052474(data_ov02_02255458.x, data_ov02_02255458.y, &obj);
    sub_02051bc4(&obj);

    work->state = 7;
    work->substate = 0;
}

/* 0x0224FD80 */
void func_ov02_0224FD80(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        sub_0204c1cc();
        sub_0204c1e4();
        work->timer = 30;
        sub_0204cca4(0, 0x100, 0, 0, 4);
        sub_0204cca4(0x900, 0x100, 0, 0, 4);
        sub_0204cca4(0xA00, 0x800, 0, 0, 4);
        sub_0204cd00(0, 0x100, 0, 0, 4);
        sub_0204cd00(0x900, 0x100, 0, 0, 4);
        sub_0204cd00(0xA00, 0x800, 0, 0, 4);
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        if (sub_0204cf24()) {
            return;
        }
        if (sub_0204cf34()) {
            return;
        }
        work->state = 8;
        work->substate = 0;
        break;
    }
}

/* 0x0224FEC4 */
/* 0x0224FEC4: cursor over 4 entries (touch / up / down), A confirms, B cancels. */
void func_ov02_0224FEC4(BattleTaskWork *work) {
    s32 action;
    u8 prev;
    u8 touched;
    TextObj text;
    if (work->substate != 0) {
        return;
    }
    prev = work->cursor;
    action = 0;
    if ((sub_02055d70(data_ov02_0225538E, 1) >> 8) != 0xFF) {
        action = 1;
    }
    if (sub_02080abc() & 1) {
        action = 1;
    } else if (sub_02080abc() & 2) {
        action = 2;
    } else {
        touched = sub_02055d70(data_ov02_022553E8, 4);
        if (touched != 0xFF) {
            work->cursor = touched;
        }
        if ((sub_02080abc() & 0x40) && work->cursor != 0) {
            work->cursor--;
        }
        if ((sub_02080abc() & 0x80) && work->cursor < 3) {
            work->cursor++;
        }
    }
    if (action == 1) {
        sub_0204bfa4(1);
        sub_0202c1a8(0xB7, 0, -1, 0xE, 0xF, 6);
        *work->unk80 = work->cursor;
        work->unk21 = 2;
        work->state = 9;
        work->substate = 0;
        return;
    }
    if (action != 2 && prev != work->cursor) {
        sub_0204bfa4(0);
        sub_020590cc(prev + 3, prev * 2);
        sub_020590cc(work->cursor + 3, work->cursor * 2 + 1);
        sub_0204a984(0, 9, 0xD, 0xE, 4, 0);
        func_ov02_0224DF88(&data_ov02_022554B0, &text);
        sub_02051330(&text);
        sub_02052a0c(&text, sub_0203d40c(work->cursor + 0x40), 0, 9999);
        sub_02052474(data_ov02_022554B0.x, data_ov02_022554B0.y, &text);
        sub_02051bc4(&text);
    }
}

/* 0x022500A0 */
void func_ov02_022500A0(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        if (work->unk22 != 2) {
            return;
        }
        sub_0202cc2c(0xB8, -1, 2);
        work->timer = 0xB4;
        work->substate++;
        break;
    case 1:
        if (--work->timer > 0) {
            return;
        }
        sub_0202cb34();
        work->state = 0xB;
        work->substate = 0;
        break;
    }
}

/* 0x02250120 */
void func_ov02_02250120(BattleTaskWork *work) {
    switch (work->substate) {
    case 0:
        sub_0202c1a8(0xB9, 0, -1, 0xE, 0xF, 6);
        work->substate++;
        break;
    case 1:
        if (sub_02080abc() & 1) {
            sub_0202cb34();
            work->substate++;
        }
        break;
    case 2:
        work->state = 0xB;
        work->substate = 0;
        break;
    }
}

/* 0x022501C8 */
void func_ov02_022501C8(BattleTaskWork *work) {
    s32 i;
    LayerSlot *p;
    Layer *l;
    LayerSlot *q;
    s32 j;
    Layer *l2;

    switch (work->substate) {
    case 0:
        work->timer = 30;
        sub_0204cd5c(0, 0x100, 0, 0, 4);
        sub_0204cd5c(0x900, 0x100, 0, 0, 4);
        sub_0204cd5c(0xA00, 0x800, 0, 0, 4);
        sub_0204cdb4(0, 0x100, 0, 0, 4);
        sub_0204cdb4(0x900, 0x100, 0, 0, 4);
        sub_0204cdb4(0xA00, 0x800, 0, 0, 4);
        work->substate++;
        return;
    case 1:
        work->timer--;
        if (work->timer > 0) {
            return;
        }
        if (sub_0204cf24() != 0) {
            return;
        }
        if (sub_0204cf34() != 0) {
            return;
        }
        i = 3;
        p = &data_ov02_0225F7BC[3];
        do {
            if (p->active == 1) {
                l = &p->layer;
                sub_0204b99c(p->bg, l->unk218);
                func_ov02_02228D14(l);
                sub_0204a984(p->bg, 0, 0, 0x20, 0x18, 0);
                p->active = 0;
            }
            p--;
            i--;
        } while (i >= 0);
        j = 3;
        q = &data_ov02_0225EF3C[3];
        do {
            if (q->active == 1) {
                l2 = &q->layer;
                sub_0204b934(q->bg, l2->unk218);
                func_ov02_02228D14(l2);
                sub_0204a8e0(q->bg, 0, 0, 0x20, 0x18, 0);
                q->active = 0;
            }
            q--;
            j--;
        } while (j >= 0);
        sub_02058dcc(1);
        sub_02058dcc(6);
        sub_02058dcc(5);
        sub_02058dcc(4);
        sub_02058dcc(3);
        sub_02058dcc(0x80);
        sub_0204d030(work->unk2C);
        sub_0204d044(work->unk34);
        if (work->unk28 == 2) {
            work->unk20 = 2;
        } else {
            work->unk20 = 1;
        }
        work->state = 0xC;
        return;
    }
}

/* 0x02250420 */
void func_ov02_02250420(BattleTaskWork *work) {
    s32 i;
    u8 n;
    void *p;

    sub_0204f208(2);
    sub_0204f208(1);
    sub_0204f208(4);
    sub_0204f208(5);
    sub_0204f25c(2);
    sub_0204f25c(1);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_0204f25c(1);
    sub_0204f25c(4);
    sub_0204f25c(5);
    sub_0203d3dc();
    sub_0204d030(-1);
    sub_0204d044(-1);
    if (work->unk20 == 1) {
        sub_02053dbc();
        sub_02053e34(work->unk7C);
        n = 0;
        for (i = 0; i < 5; i++) {
            if (work->unk7C->uids[i] != 0) {
                sub_02053eac(n, &work->unk7C->party[n]);
                sub_02053f00(work->unk7C->uids[i], work->unk7C->equip0[n]);
                sub_02053f78(work->unk7C->uids[i], work->unk7C->equip1[n]);
                sub_02053ff0(work->unk7C->uids[i], work->unk7C->equip2[n]);
                n++;
            }
        }
    }
    sub_02054040(0, *work->unk80);
    sub_02054040(1, *work->unk84);
    sub_0205b38c();
    p = work->unk70;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    p = work->unk74;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    p = work->unk78;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    p = work->unk7C;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    p = work->unk80;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    p = work->unk84;
    if (p != 0) {
        sub_020807cc();
    }
    sub_020c6d28(g_0218EA0C, p);
    data_ov02_0225ED19 = work->unk20;
}

/* 0x02250634 */
u8 func_ov02_02250634(void) {
    if (data_02180F9C != NULL) {
        return data_02180F9C->unk5B;
    }
    return 1;
}
