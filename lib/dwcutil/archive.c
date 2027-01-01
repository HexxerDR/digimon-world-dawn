/* archive.c (ov03, 0x02249E74): the files of the Wi-Fi setup screen (archive.c of Nintendo's DWC utility). Our own C.
 * rom:/dwc/utility.bin holds a file system of its own; it becomes the archive "dwc" and the current directory. Files whose name ends
 * in ".l" are compressed.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "ov03_util.h"

/* FSFile and FSArchive of the SDK: only what this file reads */
typedef struct {
    u8 pad00[0x24];
    u32 top; /* 0x24 */
    u32 bottom; /* 0x28 */
    u8 pad2c[0x1c];
} Ov03File;

typedef struct {
    u8 pad00[0x28];
    u32 base; /* 0x28 */
    u8 pad2c[0x30];
} Ov03Archive;

typedef struct {
    void *tables; /* 0x00 */
    void *openFiles[32]; /* 0x04: one is taken for every file read and given back when its data is freed */
    Ov03Stack *openFileStack; /* 0x84 */
    Ov03Archive archive; /* 0x88 */
    u16 lockId; /* 0xe4 */
} Ov03Resource;

s32 memcmp(const void *a, const void *b, u32 size); /* memcmp */
void MI_UncompressLZ8(const void *src, void *dst); /* MI_UncompressLZ8 */
void FS_NotifyArchiveAsyncEnd(Ov03Archive *arc, s32 result); /* FS_NotifyArchiveAsyncEnd */
void FS_SetArchiveProc(Ov03Archive *arc, void *proc, u32 flags); /* FS_SetArchiveProc */
s32 FS_UnloadArchiveTables(Ov03Archive *arc); /* FS_UnloadArchiveTables */
u32 FS_LoadArchiveTables(Ov03Archive *arc, void *tables, u32 size); /* FS_LoadArchiveTables */
s32 FS_UnloadArchive(Ov03Archive *arc); /* FS_UnloadArchive */
s32 FS_LoadArchive(Ov03Archive *arc, u32 base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, void *read, void *write); /* FS_LoadArchive */
void FS_ReleaseArchiveName(Ov03Archive *arc); /* FS_ReleaseArchiveName */
s32 FS_RegisterArchiveName(Ov03Archive *arc, const char *name, u32 length); /* FS_RegisterArchiveName */
void FS_InitArchive(Ov03Archive *arc); /* FS_InitArchive */
s32 FS_ChangeDir(const char *path); /* FS_ChangeDir */
s32 FS_OpenFile(void *file, const char *path); /* FS_OpenFile */
void CARD_UnlockRom(u16 lockId); /* CARD_UnlockRom */
void CARD_LockRom(u16 lockId); /* CARD_LockRom */
void CARDi_ReadRom(u32 dma, const void *src, void *dst, u32 size, void *callback, void *arg, s32 async); /* CARDi_ReadRom */

s32 cmpBack(const char *str, const char *suffix, s32 length);
s32 cbWrite(Ov03Archive *arc, const void *src, u32 position, u32 length);
void cbReadRom(void *arc);
s32 cbRead(Ov03Archive *arc, void *dst, u32 position, u32 length);
s32 userProc(Ov03File *file, s32 command);

/* 0x02250260 */
const char ARCHIVE_NAME[] = "dwc";
/* 0x02253B90 */
Ov03Resource *MemArchive;

/* 0x0224A170 DWCi_ARClInit */
void DWCi_ARClInit(void)
{
    Ov03File file;
    char path[0x80];
    u32 fnt[2];
    u32 fat[2];
    u32 base;
    u32 size;

    MemArchive = DWCi_HEAPlAllocEx(sizeof(Ov03Resource), 4);
    FS_InitFile(&file);
    if (!FS_OpenFile(&file, "rom:/dwc/utility.bin")) {
        OS_Terminate();
    }
    MemArchive->lockId = OS_GetLockID();
    base = file.top;
    FS_ReadFile(&file, fnt, sizeof(fnt));
    FS_ReadFile(&file, fat, sizeof(fat));
    FS_CloseFile(&file);
    FS_InitArchive(&MemArchive->archive);
    if (!FS_RegisterArchiveName(&MemArchive->archive, ARCHIVE_NAME, 3)) {
        OS_Terminate();
    }
    FS_SetArchiveProc(&MemArchive->archive, userProc, 0x602);
    if (!FS_LoadArchive(&MemArchive->archive, base, fat[0], fat[1], fnt[0], fnt[1], cbRead, cbWrite)) {
        OS_Terminate();
    }
    size = FS_LoadArchiveTables(&MemArchive->archive, 0, 0);
    MemArchive->tables = DWCi_HEAPlAlloc(size, 4);
    FS_LoadArchiveTables(&MemArchive->archive, MemArchive->tables, size);
    MemArchive->openFileStack = DWCi_QUElFormEx(32, MemArchive->openFiles, sizeof(void *));
    OS_SPrintf(path, "%s:/", ARCHIVE_NAME);
    FS_ChangeDir(path);
}

/* 0x0224A0E4 DWCi_ARClEnd */
void DWCi_ARClEnd(void)
{
    FS_ChangeDir("rom:/");
    FS_UnloadArchiveTables(&MemArchive->archive);
    FS_UnloadArchive(&MemArchive->archive);
    FS_ReleaseArchiveName(&MemArchive->archive);
    OS_ReleaseLockID(MemArchive->lockId);
    MemArchive->lockId = 0;
    DWCi_HEAPlFree_(&MemArchive->tables);
    MemArchive->tables = 0;
    DWCi_HEAPlFree_(&MemArchive);
}

/* 0x0224A06C userProc: holds the card while the archive is active; it cannot be written */
s32 userProc(Ov03File *file, s32 command)
{
    switch (command) {
    case 9:
        CARD_LockRom(MemArchive->lockId);
        return 0;
    case 10:
        CARD_UnlockRom(MemArchive->lockId);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

/* 0x0224A028 cbRead */
s32 cbRead(Ov03Archive *arc, void *dst, u32 position, u32 length)
{
    CARDi_ReadRom(-1, (const void *)(position + arc->base), dst, length, cbReadRom, arc, 1);
    return 6;
}

/* 0x0224A018 cbReadRom */
void cbReadRom(void *arc)
{
    FS_NotifyArchiveAsyncEnd(arc, 0);
}

/* 0x0224A010 cbWrite */
s32 cbWrite(Ov03Archive *arc, const void *src, u32 position, u32 length)
{
    return 1;
}

/* 0x02249F1C DWCi_ARClReadEx */
void *DWCi_ARClReadEx(const char *path, u32 *size, s32 align)
{
    Ov03File file;
    void *data;
    u32 length;
    s32 alignment;
    void *out;

    DWCi_QUElPopBack(MemArchive->openFileStack);
    FS_InitFile(&file);
    if (FS_OpenFile(&file, path) == 0) {
        OS_Terminate();
    }
    length = file.bottom - file.top;
    if (size != 0) {
        *size = length;
    }
    /* a compressed file goes to the end of the heap: it is freed as soon as it is unpacked */
    if (cmpBack(path, ".l", 2)) {
        alignment = -4;
    } else {
        alignment = align;
    }
    data = DWCi_HEAPlAlloc(length, alignment);
    FS_ReadFile(&file, data, length);
    FS_CloseFile(&file);
    if (alignment > 0) {
        return data;
    }
    length = *(u32 *)data >> 8;
    if (size != 0) {
        *size = length;
    }
    out = DWCi_HEAPlAlloc(length, align);
    MI_UncompressLZ8(data, out);
    DWCi_HEAPlFree_(&data);
    return out;
}

/* 0x02249EE0 DWCi_ARClRelease: data is 0 when it goes onto the stack, only the number of items counts */
void DWCi_ARClRelease(void *data)
{
    DWCi_HEAPlFree_(&data);
    DWCi_QUElPushBack(MemArchive->openFileStack, data);
}

/* 0x02249E74 cmpBack: do the last characters of both strings agree */
s32 cmpBack(const char *str, const char *suffix, s32 length)
{
    s32 la = strlen(str);
    s32 lb = strlen(suffix);
    if (la < length || lb < length) {
        return 0;
    }
    return memcmp(str + (la - length), suffix + (lb - length), length) == 0;
}
