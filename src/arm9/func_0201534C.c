#include "types.h"

/* MB_ReadSegment (newer NitroSDK mb_segment.c, relative 0.87); this build has no product-id check and no retry loops */

typedef struct {
    u32 _00;
    u32 _04;
    u8 *archName;
    u8 _0c[0x18];
    u32 imageTop;
    u32 _28;
    u32 seekPos;
    u8 _30[0x18];
} ltFSFile;

typedef struct {
    u8 _00[0x20];
    u32 arm9_romOffset;
    u32 arm9_entry;
    u32 arm9_ramAddr;
    u32 arm9_size;
    u32 arm7_romOffset;
    u32 arm7_entry;
    u32 arm7_ramAddr;
    u32 arm7_size;
    u8 _40[0x20];
    u32 normalCommandControl;
    u8 _64[0x1c];
    u32 romSize;
} ltRomHeader;

typedef struct {
    u32 offset;
    u32 length;
} ltRomRegion;

typedef struct {
    u32 rom_src;
    u32 mem_src;
    u32 mem_dst;
    u32 len;
} ltSegWindow;

extern u8 data_0211CFF0[];
extern u8 data_0211CFEC[];

s32 func_0200a95c(ltFSFile *file, void *buf, u32 len);
void func_0200ae30(ltFSFile *file);
void *func_0200a298(u8 *name, s32 type);
s32 func_0200abac(ltFSFile *file, void *arc, u32 path, u32 off, s32 flag);
void func_020075bc(const void *src, void *dst, u32 len);
void func_0200a8f0(ltFSFile *file, u32 pos, s32 origin);
void func_0201821c(u8 *cache);
void func_020181a8(u8 *cache, u32 addr, u32 size, u8 *buf, s32 state);
void func_0200aa98(ltFSFile *file);
void func_020152b8(ltSegWindow *win, u32 start, u32 end, s32 flag);
void func_02005ce4(void *buf, u32 len);
void func_02000a74(void);

BOOL func_arm9_0201534C(ltFSFile *file, void *buf, u32 len)
{
    ltRomHeader *header = (ltRomHeader *)buf;
    BOOL ok = 0;
    BOOL ownFile;
    u32 remaining;
    u8 *dst;
    u32 romSize;
    u32 pos;
    u8 *cache;
    u32 *offsets;
    ltSegWindow window;
    ltFSFile ownFileBuf;

    if (len >= 0x164) {
    remaining = len;
    dst = buf;
    ownFile = 0;
    cache = NULL;
    offsets = NULL;
    dst += 0x160;
    remaining -= 0x160;
    if (file != NULL) {
        pos = file->seekPos - file->imageTop;
        if (func_0200a95c(file, buf, 0x160) < 0x160) {
            remaining = 0;
        }
        romSize = header->romSize;
        if (romSize == 0) {
            romSize = 0x1000000;
        }
    } else {
        {
            const ltRomHeader *romHdr = (const ltRomHeader *)0x027FFE00;

            romSize = romHdr->romSize;
        }
        if (romSize == 0) {
            romSize = 0x1000000;
        }
        ownFile = 1;
        func_0200ae30(&ownFileBuf);
        func_0200abac(&ownFileBuf, func_0200a298(data_0211CFF0, 3), 0, romSize + 0x88, -1);
        file = &ownFileBuf;
        pos = file->seekPos - file->imageTop;
        func_020075bc((const void *)0x027FFE00, buf, 0x160);
        header->normalCommandControl |= 0x406000;
    }

    if (remaining >= 0x88) {
        func_0200a8f0(file, pos + romSize, 0);
        func_0200a95c(file, dst, 0x88);
        dst += 0x88;
        remaining -= 0x88;
    } else {
        remaining = 0;
    }

    if (remaining >= 0x70) {
        cache = dst;
        func_0201821c(cache);
        dst += 0x70;
        remaining -= 0x70;
        func_020181a8(cache, 0, 0x160, buf, 3);
        {
            s8 *name = (s8 *)file->archName;
            s32 i;
            for (i = 0; i < 3 && name[i] != 0; i++) {
            }
            func_020075bc(name, cache + 0x10, i);
            *(s32 *)(cache + 0x14) = i;
        }
    } else {
        remaining = 0;
    }

    if (remaining >= 0x10) {
        offsets = (u32 *)dst;
        offsets[0] = 0;
        offsets[1] = pos + file->imageTop + header->arm9_romOffset;
        offsets[2] = pos + file->imageTop + header->arm7_romOffset;
        dst += 0x10;
        remaining -= 0x10;
    } else {
        remaining = 0;
    }

    if (remaining >= header->arm9_size + header->arm7_size) {
        u32 base = file->imageTop;
        u32 arm9Pos = offsets[1] - base;

        func_0200a8f0(file, arm9Pos, 0);
        func_0200a95c(file, dst, header->arm9_size);
        func_020181a8(cache, offsets[1], header->arm9_size, dst, 3);
        dst += header->arm9_size;
        func_0200a8f0(file, offsets[2] - base, 0);
        func_0200a95c(file, dst, header->arm7_size);
        func_020181a8(cache, offsets[2], header->arm7_size, dst, 3);
        ok = 1;
    } else if (remaining >= 3 * 0x4400) {
        u32 base = file->imageTop;
        u32 arm9Addr = offsets[1];

        func_0200a8f0(file, arm9Addr - base, 0);
        func_0200a95c(file, dst, 0x4400);
        func_020181a8(cache, arm9Addr, 0x4400, dst, 3);
        func_0200a8f0(file, arm9Addr + 0x4400 - base, 0);
        func_0200a95c(file, dst + 0x4400, 0x4400);
        func_020181a8(cache, arm9Addr + 0x4400, 0x4400, dst + 0x4400, 2);
        func_0200a8f0(file, arm9Addr + 0x8800 - base, 0);
        func_0200a95c(file, dst + 0x8800, 0x4400);
        func_020181a8(cache, arm9Addr + 0x8800, 0x4400, dst + 0x8800, 2);
        ok = 1;
    }
    func_0200a8f0(file, pos, 0);

    if (ownFile) {
        func_0200aa98(&ownFileBuf);
        if (ok) {
            const ltRomRegion *part = *(const ltRomRegion **)data_0211CFEC;
            u8 *patch;

            window.rom_src = header->arm9_romOffset;
            window.mem_src = header->arm9_ramAddr - header->arm9_romOffset;
            window.mem_dst = *(u32 *)(cache + 0x48) - header->arm9_romOffset;
            window.len = len;
            func_020152b8(&window, 0x4000, 0x8000, 1);
            while (part->length != 0) {
                func_020152b8(&window, part->offset, part->offset + part->length, 0);
                part++;
            }
            patch = *(u8 **)(cache + 0x48);
            patch += (u32)func_02000a74 - header->arm9_ramAddr;
            *(u32 *)patch = 0xe12fff1e; /* bx lr */
        }
    }
    if (ok) {
        func_02005ce4(buf, len);
    }
    }
    return ok;
}
