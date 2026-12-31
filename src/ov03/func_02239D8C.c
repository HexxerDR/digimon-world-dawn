#include "types.h"

// getCharName (DWC utility scenesetaplist.c; pokebw2 template, older version that makes the icons from the first
// cell of each table): creates the security and signal icon OAMs of the access point list, reads their
// character names, and sets the OAM priority of the visible rows.

typedef struct {
    u32 attr01;
    u16 attr2;
    u16 pad;
} GXOamAttr;

typedef struct {
    u8 pad0[0x10];
    GXOamAttr *securityOams[5];  // 0x10
    GXOamAttr *signalOams[5];    // 0x24
    u8 pad38[0x42 - 0x38];
    u16 securityChars[3];        // 0x42
    u16 signalChars[4];          // 0x48
    u8 pad50;
    u8 count;                    // 0x51
} ApList;

extern ApList *data_02253AD4;
extern const u8 data_0224FCE0[3];
extern const u8 data_0224FCE4[4];

void sub_0224a9d0(s32, s32, GXOamAttr *);
GXOamAttr *sub_0224a998(s32, s32);

static inline void G2_SetOBJPriority(GXOamAttr *oam, s32 priority)
{
    oam->attr2 = (u16)((oam->attr2 & ~0xc00) | (priority << 10));
}

void func_ov03_02239D8C(void)
{
    s32 rows = data_02253AD4->count;
    s32 i;
    const u8 *cell;
    const u8 *cell2;
    u32 kind;
    u32 level;

    if (rows > 5) {
        rows = 5;
    }
    for (i = 0; i < rows; i++) {
        data_02253AD4->securityOams[i] = sub_0224a998(0, data_0224FCE0[0]);
        data_02253AD4->signalOams[i] = sub_0224a998(0, data_0224FCE4[0]);
    }
    cell = data_0224FCE0;
    for (kind = 0; kind < 3; kind++) {
        sub_0224a9d0(0, *cell, data_02253AD4->securityOams[0]);
        data_02253AD4->securityChars[kind] = data_02253AD4->securityOams[0]->attr2 & 0x3ff;
        cell++;
    }
    cell2 = data_0224FCE4;
    for (level = 0; level < 4; level++) {
        sub_0224a9d0(0, *cell2, data_02253AD4->signalOams[0]);
        data_02253AD4->signalChars[level] = data_02253AD4->signalOams[0]->attr2 & 0x3ff;
        cell2++;
    }
    for (i = 0; i < rows; i++) {
        G2_SetOBJPriority(data_02253AD4->securityOams[i], 3);
        G2_SetOBJPriority(data_02253AD4->signalOams[i], 3);
    }
}
