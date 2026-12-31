#include "types.h"
#include "ov02_b.h"
#include "nitro_hwreg.h"

typedef struct ResImage0224DFCC {
    u16 w;              /* pixels */
    u16 h;
    u8 pad4[8];
    u8 data[4];         /* 0x0C */
} ResImage0224DFCC;

typedef struct ResPalette0224DFCC {
    u8 pad0[0xC];
    s32 data;           /* 0x0C */
} ResPalette0224DFCC;

typedef struct Layer0224DFCC {
    s32 handle;         /* 0x00 */
    u8 pad4[8];
    ResPalette0224DFCC *chars;  /* 0x0C */
    s32 unk10;          /* 0x10 */
    ResImage0224DFCC *image;    /* 0x14 */
    u8 pad18[0x218 - 0x18];
    u16 unk218;         /* 0x218 */
    u8 pad21A[2];
} Layer0224DFCC;        /* 0x21C */

typedef struct Slot0224DFCC {
    u8 active;          /* 0x00 */
    u8 bg;              /* 0x01 */
    u8 pad2[2];
    Layer0224DFCC layer;/* 0x04 */
} Slot0224DFCC;         /* 0x220 */

typedef struct TabEnt0224DFCC {
    u8 bg;              /* 0x00 */
    u8 pad1[3];
    s32 resId;          /* 0x04 */
    s16 x;              /* 0x08 */
    s16 y;              /* 0x0A */
} TabEnt0224DFCC;       /* 0x0C */

extern Slot0224DFCC data_ov02_0225EF3C[4];
extern Slot0224DFCC data_ov02_0225F7BC[4];
extern TabEnt0224DFCC data_ov02_02255408[3];
extern TabEnt0224DFCC data_ov02_022553A0[2];
extern TextTemplate data_ov02_02255484;

/* file-local prototypes */
void func_02049CF0(u8 a);
void func_02049D40(u8 a);
void func_021FC2A8(void);
void func_021FC63C(s32 a, s32 b);
void func_02049E24(s32 a, s32 b, s32 c, s32 d);
void func_0204EDBC(s32 a, s32 b, s8 c);
void func_0204EF08(s32 a, s32 b, s32 c);
void func_0205967C(void);
void func_02058B74(void);
void func_0204E848(s32 a, s32 b);
void func_02228CD0(s32 id, void *res);
u16 func_0204A368(s32 a, s32 b, s32 c);
void func_0204CBB4(u16 pos, u16 w, s32 pal);
void func_0204A3D0(WindowParams *p);
s32 func_0204D180(s16 a, s16 b, s16 c, s32 d, s32 e);
s32 func_0204D1B0(s16 a, s16 b, s16 c, s32 d, s32 e);
void func_0204C19C(void);
void func_0204C1B4(void);
void func_02067828(void);
s32 func_0206871C(s32 a, s32 b);
s32 func_020687D0(s32 a, s32 b, s32 c, s32 d);
void func_02058B9C(u16 a, s16 b, s16 c, u16 d, s32 e, s32 f);
void func_02059024(s32 id, u8 b);
void func_0203D354(s32 a);
void func_02002860(void *reg, s32 a, s32 b, s32 c, s32 d);
void func_0205B368(s32 a, s32 b);

s32 *func_02032EA0(void);
void func_0205A238(s8 idx, s32 id, s16 a, s16 b);
void func_02059914(s8 idx);
void func_02059940(s8 idx, s16 x, s16 y);
void func_0205A1D4(s8 idx, u16 v);
void func_ov02_0224EF10(u8 n);

/* UI task init: substate 0 loads the two screens, substate 1 fills the unit list. */
void func_ov02_0224DFCC(BattleTaskWork *work)
{
    s32 k;
    u32 size;
    u32 pos;
    TabEnt0224DFCC *entry;
    Slot0224DFCC *slot;
    u32 i;
    Layer0224DFCC *layer;
    TabEnt0224DFCC *entry2;
    Slot0224DFCC *slot2;
    u32 i2;
    u32 pos2;
    u32 size2;
    Layer0224DFCC *layer2;
    u8 count;
    s32 *party;
    PartyDigimon *mon;
    WindowParams wp;
    TextObj obj;

    switch (work->substate) {
    case 0:
        func_0202EB88(0);
        func_02049CF0(0x1f);
        func_02049D40(0x1f);
        func_021FC2A8();
        func_021FC63C(-1, 0);
        func_0204B64C(0, 0, 0);
        func_0204B64C(1, 0, 0);
        func_0204B64C(2, 0, 0);
        func_0204B64C(3, 0, 0);
        func_0204B62C(0, 0, 0);
        func_0204B62C(1, 0, 0);
        func_0204B62C(2, 0, 0);
        func_0204B62C(3, 0, 0);
        func_02049D94(0, 1, 2, 3);
        func_02049E24(0, 2, 1, 3);
        func_0204EDBC(2, 1, 0xa);
        func_0204EDBC(1, 2, 0x10);
        func_0204EDBC(4, 3, 0x10);
        func_0204EDBC(5, 4, 0x10);
        func_0204EF08(2, 5, 0xc);
        func_0204EF08(1, 6, 0xe);
        func_0204EF08(4, 7, 0xe);
        func_0204EF08(5, 8, 0xe);
        func_0204EF08(1, 9, 0x10);
        func_0204EF08(4, 0xa, 0x10);
        func_0204EF08(5, 0xb, 0x10);
        func_0205967C();
        func_02058B74();
        func_0204E848(0, 1);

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
            func_02228CD0(entry->resId, layer);
            layer->unk218 = func_0204A32C(slot->bg, -1, layer->unk10);
            size = func_0207E2E4(layer->handle, layer->chars) >> 1;
            func_0204CBA0((u16)pos, (u16)size, layer->chars->data);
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
            func_0204A3A4(&wp);
            func_0204B62C(slot->bg, 0, 0);
            slot->active = 1;
            pos += size;
            entry++;
            slot++;
        }
        *(s32 *)((u8 *)work + 0x2c) = func_0204D180(2, 0xe, 6, 1, 0x2710);
        func_02228CD0(2, &data_ov02_0225ED20);

        pos2 = 0x40;
        entry2 = data_ov02_022553A0;
        slot2 = data_ov02_0225F7BC;
        for (i2 = 0; i2 < 2; i2++) {
            layer2 = &slot2->layer;
            slot2->bg = entry2->bg;
            func_02228CD0(entry2->resId, layer2);
            layer2->unk218 = func_0204A368(slot2->bg, -1, layer2->unk10);
            size2 = func_0207E2E4(layer2->handle, layer2->chars) >> 1;
            func_0204CBB4((u16)pos2, (u16)size2, layer2->chars->data);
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
            func_0204A3D0(&wp);
            func_0204B64C(entry2->bg, 0, 0);
            slot2->active = 1;
            pos2 += size2;
            entry2++;
            slot2++;
        }
        func_0204C19C();
        func_0204C1B4();
        func_02067828();
        func_0206871C(0, 0);
        work->unk29 = (u8)func_020687D0(0, 1, 1, 8);
        *(s32 *)((u8 *)work + 0x34) = func_0204D1B0(0x42, 0xe, 6, 1, 0x2710);

        func_02058B9C(0x1eb, 0, 8, 0xf, 0, 0x80);
        func_02058EB8(0x80);
        func_02058B9C(0x1f1, 0x18, 0x90, 3, 0, 0);
        func_02058EB8(0);
        func_02059024(0, 1);
        func_02058B9C(0x21c, 0x10, 0xa8, 0xd, 0, 1);
        func_02058EB8(1);
        func_02059024(1, 1);
        func_02058B9C(0x179, 0xb8, 0x98, 0xe, 0, 2);
        func_02058EB8(2);
        func_02059024(2, 1);
        func_0203D354(0);

        func_ov02_0224DF88(&data_ov02_02255484, &obj);
        func_02051330(&obj);
        func_02052A0C(&obj, func_0203D40C(0x3e), 0, 0x270f);
        func_02052474(*(s16 *)(&data_ov02_0225538C + 0xf8), *(s16 *)(&data_ov02_0225538C + 0xfa), &obj);
        func_02051BC4(&obj);

        func_02002860((void *)REG_BLDCNT_ADDR, 2, 0x1d, 0xa, 0xc);
        func_0205B368(7, 0xf);
        work->substate++;
        break;
    case 1:
        party = func_02032EA0();
        for (k = 0; k < 10; k++) {
            work->unk48[k] = *party++;
        }
        count = 0;
        for (k = 0, party = work->unk48; k < 10; k++) {
            if (*party != 0) {
                mon = GetPartyDigimon(*party);
                func_0205A238(count, mon->unk0, mon->maxHp, mon->maxMp);
                func_02059914(count);
                if (k < 5) {
                    func_02059940(count, k * 0x30 + 8, 0x60);
                } else {
                    func_02059940(count, (k - 5) * 0x30 + 0x68, 0x90);
                }
                func_0205A1D4(count, 2);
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
        func_0204BECC(0x1c);
        work->state = 1;
        work->substate = 0;
        break;
    }
}