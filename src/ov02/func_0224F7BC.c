#include "types.h"
#include "ov02_b.h"

typedef struct ResImage0224F7BC {
    u16 w;              /* pixels */
    u16 h;
    u8 pad4[8];
    u8 data[4];         /* 0x0C */
} ResImage0224F7BC;

typedef struct ResPalette0224F7BC {
    u8 pad0[0xC];
    s32 data;           /* 0x0C */
} ResPalette0224F7BC;

typedef struct Layer0224F7BC {
    s32 handle;         /* 0x00 */
    u8 pad4[8];
    ResPalette0224F7BC *chars;  /* 0x0C */
    s32 unk10;          /* 0x10 */
    ResImage0224F7BC *image;    /* 0x14 */
    u8 pad18[0x218 - 0x18];
    u16 unk218;         /* 0x218 */
    u8 pad21A[2];
} Layer0224F7BC;        /* 0x21C */

typedef struct Slot0224F7BC {
    u8 active;          /* 0x00 */
    u8 bg;              /* 0x01 */
    u8 pad2[2];
    Layer0224F7BC layer;/* 0x04 */
} Slot0224F7BC;         /* 0x220 */

typedef struct TabEnt0224F7BC {
    u8 bg;              /* 0x00 */
    u8 pad1[3];
    s32 resId;          /* 0x04 */
    s16 x;              /* 0x08 */
    s16 y;              /* 0x0A */
} TabEnt0224F7BC;       /* 0x0C */

extern Slot0224F7BC data_ov02_0225EF3C[4];
extern Slot0224F7BC data_ov02_0225F7BC[4];
extern TabEnt0224F7BC data_ov02_022553B8[];
extern TabEnt0224F7BC data_ov02_022553D0[];
extern TextTemplate data_ov02_0225542C;
extern TextTemplate data_ov02_02255458;

/* file-local prototypes (widths from the ROM callers where noted) */
void func_02228CD0(s32 id, void *res);
u16 func_0204A368(s32 a, s32 b, s32 c);
void func_0204CBB4(u16 pos, u16 w, s32 pal);
void func_0204A3D0(WindowParams *p);
s32 func_0204D180(s16 a, s16 b, s16 c, s32 d, s32 e);
s32 func_0204D1B0(s16 a, s16 b, s16 c, s32 d, s32 e);
void func_02049E24(s32 a, s32 b, s32 c, s32 d);

void func_ov02_0224F7BC(BattleTaskWork *work)
{
    u32 i;
    u8 n;
    u32 size;
    u32 pos;
    TabEnt0224F7BC *entry;
    Slot0224F7BC *slot;
    Layer0224F7BC *layer;
    Slot0224F7BC *slot2;
    u32 pos2;
    u8 n2;
    u32 i2;
    TabEnt0224F7BC *entry2;
    u32 size2;
    Layer0224F7BC *layer2;
    WindowParams wp;
    TextObj obj;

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

    pos = 0;
    n = 0;
    slot = data_ov02_0225EF3C;
    for (i = 0; i < 2; i++) {
        if (slot->active == 0) {
            entry = &data_ov02_022553B8[n];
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
            wp.h = layer->image->h / 8;
            wp.data = layer->image->data;
            wp.unk18 = layer->image->w / 8;
            wp.unk1A = layer->image->h / 8;
            func_0204A3A4(&wp);
            func_0204B62C(slot->bg, 0, 0);
            slot->active = 1;
            n++;
            pos += size;
        }
        slot++;
    }
    *(s32 *)((u8 *)work + 0x2c) = func_0204D180(1, 0xc, 6, 1, 0x2710);

    pos2 = 0;
    n2 = 0;
    slot2 = data_ov02_0225F7BC;
    for (i2 = 0; i2 < 2; i2++) {
        if (slot2->active == 0) {
            entry2 = &data_ov02_022553D0[n2];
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
            func_0204B64C(slot2->bg, 0, 0);
            slot2->active = 1;
            n2++;
            pos2 += size2;
        }
        slot2++;
    }
    *(s32 *)((u8 *)work + 0x34) = func_0204D1B0(1, 0xc, 6, 1, 0x2710);

    func_02058B9C(0x1ec, 0, 8, 0xf, 0, 0x80);
    func_02058EB8(0x80);
    work->cursor = 0;
    func_02058B9C(0x21b, 0x40, 0x10, 3, 0, 3);
    func_02058EB8(3);
    func_020590CC(3, 1);
    func_02059024(3, 1);
    func_02058B9C(0x21b, 0x40, 0x30, 3, 0, 4);
    func_02058EB8(4);
    func_020590CC(4, 2);
    func_02059024(4, 1);
    func_02058B9C(0x21b, 0x40, 0x50, 3, 0, 5);
    func_02058EB8(5);
    func_020590CC(5, 4);
    func_02059024(5, 1);
    func_02058B9C(0x21b, 0x40, 0x70, 3, 0, 6);
    func_02058EB8(6);
    func_020590CC(6, 6);
    func_02059024(6, 1);
    func_02058B9C(0x21c, 0x10, 0xa8, 0xd, 0, 1);
    func_02058EB8(1);
    func_02059024(1, 1);
    func_0203D354(0);

    func_ov02_0224DF88(&data_ov02_0225542C, &obj);
    func_02051330(&obj);
    func_02052A0C(&obj, func_0203D40C(0x3f), 0, 0x270f);
    func_02052474(*(s16 *)(&data_ov02_0225538C + 0xa0), *(s16 *)(&data_ov02_0225538C + 0xa2), &obj);
    func_02051BC4(&obj);

    func_ov02_0224DF88(&data_ov02_02255458, &obj);
    func_02051330(&obj);
    func_02052A0C(&obj, func_0203D40C(0x40), 0, 0x270f);
    func_02052474(*(s16 *)(&data_ov02_0225538C + 0xcc), *(s16 *)(&data_ov02_0225538C + 0xce), &obj);
    func_02051BC4(&obj);

    work->state = 7;
    work->substate = 0;
}