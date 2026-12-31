#include "types.h"

// name in pokediamond's asm: ov13_02233698 (template write, shape 0.95, used as a guide)

typedef struct Page {
    u8 pad0[0xe7];
    u8 setType;
    u8 pad1[0xef - 0xe8];
    u8 state;
    u8 pad2[0xfe - 0xf0];
    u16 crc;
} Page;

typedef struct Settings {
    Page pages[4];
    u8 pad[0x4f8 - 0x400];
    u8 crcTable[0x20];
} Settings;

void sub_02007528(u8 *, s32, s32);
u16 sub_020192e8(void *, void *, s32);
void *sub_0224bb48(s32, s32);
void sub_020a9784(void *, void *, void *);
void func_0224BAD4(void *);

extern Settings *data_02253B50;

void func_ov03_022441DC(s32 index)
{
    u8 status = data_02253B50->pages[index].setType;
    u32 bit = 1 << index;
    s32 used = 0;
    s32 write[4];
    void *scratch;
    s32 i;

    sub_02007528((u8 *)write, 0, 0x10);
    write[index] = 1;

    if (index <= 2) {
        if (data_02253B50->pages[0].state & bit) {
            used = 1;
        }
        if (status == 0xff && used) {
            data_02253B50->pages[0].state &= ~bit;
            data_02253B50->pages[1].state &= ~bit;
            write[1] = 1;
            write[0] = 1;
        } else if (status != 0xff && !used) {
            data_02253B50->pages[0].state |= bit;
            data_02253B50->pages[1].state |= bit;
            write[1] = 1;
            write[0] = 1;
        }
    }

    for (i = 0; i < 4; i++) {
        if (write[i]) {
            data_02253B50->pages[i].crc = sub_020192e8(data_02253B50->crcTable, &data_02253B50->pages[i], 0xfe);
        }
    }

    scratch = sub_0224bb48(0x100, 0x20);
    sub_020a9784(data_02253B50, write, scratch);
    func_0224BAD4(&scratch);
}
