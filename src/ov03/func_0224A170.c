#include "types.h"

// DWCi_ARClInit (DWC utility archive.c; pokebw2 template)

typedef struct {
    u8 pad[0x24];
    u32 top;
    u8 pad28[0x20];
} FSFile;

typedef struct {
    void *tables;           // 0x00
    void *openFiles[32];    // 0x04
    void *openFileStack;    // 0x84
    u8 archive[0x5c];       // 0x88
    u16 lockId;             // 0xe4
} DWCUtilResource;

extern DWCUtilResource *data_02253B90;
extern char data_022514C8[];
extern char data_02250260[];
extern char data_022514E0[];
extern u8 data_0224A06C[];
extern u8 data_0224A028[];
extern u8 data_0224A010[];

void *sub_0224bb24(u32, s32);
void *sub_0224bb48(u32, s32);
void sub_0200ae30(FSFile *);
s32 sub_0200aae0(FSFile *, const char *);
void sub_02006fdc(void);
s32 sub_02003c48(void);
s32 sub_0200a95c(FSFile *, void *, s32);
s32 sub_0200aa98(FSFile *);
void sub_0200a2e8(void *);
s32 sub_0200a1d8(void *, const char *, s32);
void sub_02009d10(void *, void *, u32);
s32 sub_0200a0c8(void *, u32, u32, u32, u32, u32, void *, void *);
u32 sub_02009ed4(void *, void *, u32);
s32 sub_0224ab98(s32, void *, s32);
void sub_02004934(char *, const char *, ...);
s32 sub_0200a89c(const char *);

static inline u32 FS_GetFileImageTop(FSFile *file)
{
    return file->top;
}

void func_ov03_0224A170(void)
{
    FSFile file;
    char path[0x80];
    u32 fnt[2];
    u32 fat[2];
    u32 base;
    u32 size;

    data_02253B90 = sub_0224bb24(sizeof(DWCUtilResource), 4);
    sub_0200ae30(&file);
    if (!sub_0200aae0(&file, data_022514C8)) {
        sub_02006fdc();
    }
    data_02253B90->lockId = sub_02003c48();
    base = FS_GetFileImageTop(&file);
    sub_0200a95c(&file, fnt, sizeof(fnt));
    sub_0200a95c(&file, fat, sizeof(fat));
    sub_0200aa98(&file);
    sub_0200a2e8(data_02253B90->archive);
    if (!sub_0200a1d8(data_02253B90->archive, data_02250260, 3)) {
        sub_02006fdc();
    }
    sub_02009d10(data_02253B90->archive, data_0224A06C, 0x602);
    if (!sub_0200a0c8(data_02253B90->archive, base, fat[0], fat[1], fnt[0], fnt[1], data_0224A028, data_0224A010)) {
        sub_02006fdc();
    }
    size = sub_02009ed4(data_02253B90->archive, 0, 0);
    data_02253B90->tables = sub_0224bb48(size, 4);
    sub_02009ed4(data_02253B90->archive, data_02253B90->tables, size);
    data_02253B90->openFileStack = (void *)sub_0224ab98(32, data_02253B90->openFiles, sizeof(void *));
    sub_02004934(path, data_022514E0, data_02250260);
    sub_0200a89c(path);
}
