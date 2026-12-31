#include "types.h"
#include "ov02_b.h"

typedef struct Work0224D938 {
    u8 unk0[0x1C];
    u8 state;
    u8 substate;
    u8 unk1E[3];
    u8 unk21;
    u8 unk22;
    u8 unk23;
    u8 unk24[4];
    u8 unk28;
    u8 unk29[0x70 - 0x29];
    void *unk70;
    void *unk74;
    void *unk78;
    void *unk7C;
    void *unk80;
    void *unk84;
} Work0224D938;

extern void *data_0218EA0C;
extern u32 data_0218EA10;
extern u8 data_ov02_0224DCC8[];
void *func_020C6D68(void *heap, s32 size, s32 align);
void func_020807B4(void);
s32 func_0202A5F4(void);
u32 func_020807F4(void);
void func_020D9A9C(void *fn);
void func_ov02_0224DCD8(void);

static inline void *Alloc0224D938(s32 size, s32 align) {
    void *p;
    u32 v;
    p = func_020C6D68(data_0218EA0C, size, align);
    if (p != 0) {
        func_020807B4();
    }
    if (func_0202A5F4() != 0) {
        v = func_020807F4();
        if (v <= data_0218EA10) {
            v = data_0218EA10;
        }
        data_0218EA10 = v;
    }
    return p;
}

void func_ov02_0224D938(void) {
    Work0224D938 *work = CreateTask(func_ov02_0224DCD8, 0x118);
    work->state = 0;
    work->substate = 0;
    work->unk21 = 0;
    work->unk22 = 0;
    work->unk23 = 0;
    work->unk28 = 0;
    work->unk70 = Alloc0224D938(2, 4);
    work->unk74 = Alloc0224D938(2, 4);
    work->unk78 = Alloc0224D938(0x454, 4);
    work->unk7C = Alloc0224D938(0x454, 4);
    work->unk80 = Alloc0224D938(1, 4);
    work->unk84 = Alloc0224D938(1, 4);
    func_0204E82C(0, 1);
    data_ov02_0225ED18.unk1[0] = 0;
    func_020D9A9C(data_ov02_0224DCC8);
    data_ov02_0225ED18.unk4 = 0;
}
