#include "types.h"
#include "arm9_aa.h"

typedef struct {
    s32 fmt;
    s32 extended;
    u32 size;
    void *raw;
} Palette0204EB04;

typedef struct {
    s32 palette;
    s32 chars;
    s32 cells;
} Files0204EB04;

typedef struct {
    u16 flags;
    u16 unk2;
    u8 screen;
    u16 slot;
    s16 refs;
    s16 palSlot;
    u8 padC[8];
    s32 paletteFile;
    s32 charFile;
    s32 cellFile;
    Palette0204EB04 *palette;
    void *charData;
    void *cellData;
} Gfx0204EB04;

extern Gfx0204EB04 *sub_0204F4FC(u32);
extern s32 sub_02081ebc(void **, s32);
extern s32 sub_02081fb8(void **, s32);
extern u16 sub_0204a368(u8, s32, void *);
extern s32 sub_02081f64(Palette0204EB04 **, s32);
extern u32 sub_0207e2e4(s32, Palette0204EB04 *);
extern void sub_0204cbb4(s32, s32, void *);

void func_arm9_0204EB04(Files0204EB04 *files, u32 id, s32 a, s32 palSlot, u8 screen)
{
    Gfx0204EB04 *o = sub_0204F4FC(id);
    u32 size;

    if (o->flags & 1) {
        o->refs++;
        return;
    }
    o->flags = 5;
    o->unk2 = 0xffff;
    o->refs = 1;
    o->screen = screen;
    o->charFile = sub_02081ebc(&o->charData, files->chars);
    o->paletteFile = 0;
    o->cellFile = 0;
    if (files->cells != 0) {
        o->cellFile = sub_02081fb8(&o->cellData, files->cells);
        if (a == -1) {
            o->flags |= 2;
        }
        o->slot = sub_0204a368(screen, a, o->charData);
        o->charFile = 0;
    } else {
        o->flags |= 0x10;
    }
    if (palSlot < 0) {
        o->palSlot = -palSlot;
        return;
    }
    o->palSlot = palSlot;
    if (files->palette != 0) {
        o->paletteFile = sub_02081f64(&o->palette, files->palette);
        size = sub_0207e2e4(o->paletteFile, o->palette);
        sub_0204cbb4(palSlot << 4, size >> 1, o->palette->raw);
        o->paletteFile = 0;
    }
}

