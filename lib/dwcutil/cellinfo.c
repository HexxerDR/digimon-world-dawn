/* ov03_0224a950: the pictures of the Wi-Fi setup screen that consist of several sprites, from one file for each screen (cellinfo.c of
 * Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_e.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

/* an entry of the table at the start of the file */
typedef struct {
    u16 count; /* sprites */
    u32 offset; /* of their attributes, 3 halfwords each, from the start of the file */
} Ov03CellInfo;

Ov03CellInfo *data_02253B98[2];

/* 0x0224AA8C DWCi_CEINlRead */
void func_ov03_0224AA8C(s32 screen, const char *path)
{
    u32 size;

    data_02253B98[screen] = func_ov03_02249F1C(path, &size, 4);
}

/* 0x0224AA64 DWCi_CEINlRelease */
void func_ov03_0224AA64(s32 screen)
{
    func_ov03_02249EE0(data_02253B98[screen]);
    data_02253B98[screen] = 0;
}

/* 0x0224A9D0 DWCi_CEINlSet */
void func_ov03_0224A9D0(s32 screen, s32 cell, Ov03Oam *oam)
{
    Ov03CellInfo *info = data_02253B98[screen];
    const u16 *attributes = (const u16 *)((const u8 *)info + info[cell].offset);
    u16 count = info[cell].count;
    Ov03Oam entry;
    s32 i;

    sub_02007478(0, &entry, sizeof(entry));
    for (i = 0; i < count; i++, attributes += 3, oam++) {
        sub_0200745c(attributes, &entry, 6);
        sub_0200748c(&entry, oam, sizeof(entry));
    }
}

/* 0x0224A998 DWCi_CEINlSetExObj: for a cell of one sprite */
Ov03Oam *func_ov03_0224A998(s32 screen, s32 cell)
{
    Ov03Oam entry;
    Ov03Oam *oam = func_ov03_0224C504(screen, &entry);

    func_ov03_0224A9D0(screen, cell, oam);
    return oam;
}

/* 0x0224A950 DWCi_CEINlSetExCell */
Ov03Cell *func_ov03_0224A950(s32 screen, s32 cell, s32 fromFront)
{
    Ov03Cell *run = func_ov03_0224A6B8(screen, data_02253B98[screen][cell].count, fromFront);

    func_ov03_0224A9D0(screen, cell, func_ov03_0224A620(run, 0));
    return run;
}
