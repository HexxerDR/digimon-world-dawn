/* cellInfo.c (ov03, 0x0224A950): the pictures of the Wi-Fi setup screen that consist of several sprites, from one file for each screen (cellinfo.c of
 * Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "ov03_util.h"
#include "ov03_w5o16.h"

/* an entry of the table at the start of the file */
typedef struct {
    u16 count; /* sprites */
    u32 offset; /* of their attributes, 3 halfwords each, from the start of the file */
} Ov03CellInfo;

/* 0x02253B98 */
Ov03CellInfo *cellinfo_File[2];

/* 0x0224AA8C DWCi_CEINlRead */
void DWCi_CEINlRead(s32 screen, const char *path)
{
    u32 size;

    cellinfo_File[screen] = DWCi_ARClReadEx(path, &size, 4);
}

/* 0x0224AA64 DWCi_CEINlRelease */
void DWCi_CEINlRelease(s32 screen)
{
    DWCi_ARClRelease(cellinfo_File[screen]);
    cellinfo_File[screen] = 0;
}

/* 0x0224A9D0 DWCi_CEINlSet */
void DWCi_CEINlSet(s32 screen, s32 cell, Ov03Oam *oam)
{
    Ov03CellInfo *info = cellinfo_File[screen];
    const u16 *attributes = (const u16 *)((const u8 *)info + info[cell].offset);
    u16 count = info[cell].count;
    Ov03Oam entry;
    s32 i;

    MIi_CpuClear32(0, &entry, sizeof(entry));
    for (i = 0; i < count; i++, attributes += 3, oam++) {
        MIi_CpuCopy16(attributes, &entry, 6);
        MIi_CpuCopy32(&entry, oam, sizeof(entry));
    }
}

/* 0x0224A998 DWCi_CEINlSetExObj: for a cell of one sprite */
Ov03Oam *DWCi_CEINlSetExObj(s32 screen, s32 cell)
{
    Ov03Oam entry;
    Ov03Oam *oam = DWCi_OBJlFormGx(screen, &entry);

    DWCi_CEINlSet(screen, cell, oam);
    return oam;
}

/* 0x0224A950 DWCi_CEINlSetExCell */
Ov03Cell *DWCi_CEINlSetExCell(s32 screen, s32 cell, s32 fromFront)
{
    Ov03Cell *run = DWCi_CELLlForm(screen, cellinfo_File[screen][cell].count, fromFront);

    DWCi_CEINlSet(screen, cell, DWCi_CELLlGetObj(run, 0));
    return run;
}
