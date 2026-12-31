/* ov03_02249e74: the files of the Wi-Fi setup screen (archive.c of Nintendo's DWC utility). Our own C.
 * rom:/dwc/utility.bin holds a file system of its own; it becomes the archive "dwc" and the current directory. Files whose name ends
 * in ".l" are compressed.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_e.h"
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

s32 sub_0201a1c0(const void *a, const void *b, u32 size); /* memcmp */
void sub_020076f4(const void *src, void *dst); /* MI_UncompressLZ8 */
void sub_02009c90(Ov03Archive *arc, s32 result); /* FS_NotifyArchiveAsyncEnd */
void sub_02009d10(Ov03Archive *arc, void *proc, u32 flags); /* FS_SetArchiveProc */
s32 sub_02009e3c(Ov03Archive *arc); /* FS_UnloadArchiveTables */
u32 sub_02009ed4(Ov03Archive *arc, void *tables, u32 size); /* FS_LoadArchiveTables */
s32 sub_0200a000(Ov03Archive *arc); /* FS_UnloadArchive */
s32 sub_0200a0c8(Ov03Archive *arc, u32 base, u32 fat, u32 fatSize, u32 fnt, u32 fntSize, void *read, void *write); /* FS_LoadArchive */
void sub_0200a140(Ov03Archive *arc); /* FS_ReleaseArchiveName */
s32 sub_0200a1d8(Ov03Archive *arc, const char *name, u32 length); /* FS_RegisterArchiveName */
void sub_0200a2e8(Ov03Archive *arc); /* FS_InitArchive */
s32 sub_0200a89c(const char *path); /* FS_ChangeDir */
s32 sub_0200aae0(void *file, const char *path); /* FS_OpenFile */
void sub_0200eb28(u16 lockId); /* CARD_UnlockRom */
void sub_0200eb48(u16 lockId); /* CARD_LockRom */
void sub_0200f730(u32 dma, const void *src, void *dst, u32 size, void *callback, void *arg, s32 async); /* CARDi_ReadRom */

s32 func_ov03_02249E74(const char *str, const char *suffix, s32 length);
s32 func_ov03_0224A010(Ov03Archive *arc, const void *src, u32 position, u32 length);
void func_ov03_0224A018(void *arc);
s32 func_ov03_0224A028(Ov03Archive *arc, void *dst, u32 position, u32 length);
s32 func_ov03_0224A06C(Ov03File *file, s32 command);

const char data_02250260[] = "dwc";
Ov03Resource *data_02253B90;

/* 0x0224A170 DWCi_ARClInit */
void func_ov03_0224A170(void)
{
    Ov03File file;
    char path[0x80];
    u32 fnt[2];
    u32 fat[2];
    u32 base;
    u32 size;

    data_02253B90 = func_ov03_0224BB24(sizeof(Ov03Resource), 4);
    sub_0200ae30(&file);
    if (!sub_0200aae0(&file, "rom:/dwc/utility.bin")) {
        sub_02006fdc();
    }
    data_02253B90->lockId = sub_02003c48();
    base = file.top;
    sub_0200a95c(&file, fnt, sizeof(fnt));
    sub_0200a95c(&file, fat, sizeof(fat));
    sub_0200aa98(&file);
    sub_0200a2e8(&data_02253B90->archive);
    if (!sub_0200a1d8(&data_02253B90->archive, data_02250260, 3)) {
        sub_02006fdc();
    }
    sub_02009d10(&data_02253B90->archive, func_ov03_0224A06C, 0x602);
    if (!sub_0200a0c8(&data_02253B90->archive, base, fat[0], fat[1], fnt[0], fnt[1], func_ov03_0224A028, func_ov03_0224A010)) {
        sub_02006fdc();
    }
    size = sub_02009ed4(&data_02253B90->archive, 0, 0);
    data_02253B90->tables = func_ov03_0224BB48(size, 4);
    sub_02009ed4(&data_02253B90->archive, data_02253B90->tables, size);
    data_02253B90->openFileStack = func_ov03_0224AB98(32, data_02253B90->openFiles, sizeof(void *));
    sub_02004934(path, "%s:/", data_02250260);
    sub_0200a89c(path);
}

/* 0x0224A0E4 DWCi_ARClEnd */
void func_ov03_0224A0E4(void)
{
    sub_0200a89c("rom:/");
    sub_02009e3c(&data_02253B90->archive);
    sub_0200a000(&data_02253B90->archive);
    sub_0200a140(&data_02253B90->archive);
    sub_02003ca0(data_02253B90->lockId);
    data_02253B90->lockId = 0;
    func_ov03_0224BAD4(&data_02253B90->tables);
    data_02253B90->tables = 0;
    func_ov03_0224BAD4(&data_02253B90);
}

/* 0x0224A06C userProc: holds the card while the archive is active; it cannot be written */
s32 func_ov03_0224A06C(Ov03File *file, s32 command)
{
    switch (command) {
    case 9:
        sub_0200eb48(data_02253B90->lockId);
        return 0;
    case 10:
        sub_0200eb28(data_02253B90->lockId);
        return 0;
    case 1:
        return 4;
    default:
        return 8;
    }
}

/* 0x0224A028 cbRead */
s32 func_ov03_0224A028(Ov03Archive *arc, void *dst, u32 position, u32 length)
{
    sub_0200f730(-1, (const void *)(position + arc->base), dst, length, func_ov03_0224A018, arc, 1);
    return 6;
}

/* 0x0224A018 cbReadRom */
void func_ov03_0224A018(void *arc)
{
    sub_02009c90(arc, 0);
}

/* 0x0224A010 DWCUtilRomResource_WriteArchive */
s32 func_ov03_0224A010(Ov03Archive *arc, const void *src, u32 position, u32 length)
{
    return 1;
}

/* 0x02249F1C DWCi_ARClReadEx */
void *func_ov03_02249F1C(const char *path, u32 *size, s32 align)
{
    Ov03File file;
    void *data;
    u32 length;
    s32 alignment;
    void *out;

    func_ov03_0224AABC(data_02253B90->openFileStack);
    sub_0200ae30(&file);
    if (sub_0200aae0(&file, path) == 0) {
        sub_02006fdc();
    }
    length = file.bottom - file.top;
    if (size != 0) {
        *size = length;
    }
    /* a compressed file goes to the end of the heap: it is freed as soon as it is unpacked */
    if (func_ov03_02249E74(path, ".l", 2)) {
        alignment = -4;
    } else {
        alignment = align;
    }
    data = func_ov03_0224BB48(length, alignment);
    sub_0200a95c(&file, data, length);
    sub_0200aa98(&file);
    if (alignment > 0) {
        return data;
    }
    length = *(u32 *)data >> 8;
    if (size != 0) {
        *size = length;
    }
    out = func_ov03_0224BB48(length, align);
    sub_020076f4(data, out);
    func_ov03_0224BAD4(&data);
    return out;
}

/* 0x02249EE0 DWCi_ARClRelease: data is 0 when it goes onto the stack, only the number of items counts */
void func_ov03_02249EE0(void *data)
{
    func_ov03_0224BAD4(&data);
    func_ov03_0224AB14(data_02253B90->openFileStack, data);
}

/* 0x02249E74 cmpBack: do the last characters of both strings agree */
s32 func_ov03_02249E74(const char *str, const char *suffix, s32 length)
{
    s32 la = sub_0201db5c(str);
    s32 lb = sub_0201db5c(suffix);
    if (la < length || lb < length) {
        return 0;
    }
    return sub_0201a1c0(str + (la - length), suffix + (lb - length), length) == 0;
}
