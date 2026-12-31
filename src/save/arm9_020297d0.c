/* Merged source file: arm9 0x020297D0-0x0202A56C, 28 functions: saving to the backup memory.
 *   .bss    0x02134984-0x02134A40   the save state with its hash context and digest */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/arm9_lib_d.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_f.h"
#include "shared/arm9_game_g.h"
#include "shared/overlays.h"
#include "shared/globals.h"
#include "shared/globals_b.h"
#include "shared/globals_c.h"
#include "shared/globals_d.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_g.h"
#include "shared/structs.h"
#include "shared/structs_b.h"
#include "shared/structs_c.h"
#include "shared/structs_e.h"
#include "shared/arm9_args.h"

/* The save ID: 8 bytes at +0x10 of the save data, copied into the state and compared with the block read back. */
typedef struct {
    u32 w[2];
} SaveId;

/* the head of the save data handed to 0x0202981C */
typedef struct {
    u8 pad0[0x10];
    SaveId id;          /* 0x10 */
} SaveHead;

typedef struct {
    u32 w[4];
} SaveDigest;

/* reads or writes `size` bytes at `offset` of the backup memory */
typedef s32 (*SaveAccess)(u32 offset, void *buffer, u32 size);

/* Saving */
typedef struct {
    s32 status;         /* 0x00 */
    s32 error;          /* 0x04 */
    s32 result;         /* 0x08: of the card library */
    s32 type;           /* 0x0c: backup type */
    s32 lockId;         /* 0x10 */
    SaveAccess read;    /* 0x14 */
    SaveAccess write;   /* 0x18 */
    u32 *buffer;        /* 0x1c: work buffer, one slot */
    u32 slotSize;       /* 0x20 */
    void *data;         /* 0x24 */
    u32 size;           /* 0x28 */
    SaveId id;          /* 0x2c */
    u32 slots;          /* 0x34 */
    s32 current;        /* 0x38: newest slot, -1 = none */
    u32 index;          /* 0x3c: next slot to look at */
    s32 found;          /* 0x40 */
    s32 count;          /* 0x44: counter of the found slot */
    u32 offset;         /* 0x48 */
    s32 state;          /* 0x4c */
    s32 next;           /* 0x50: state after the card is ready */
    u8 hash[0x58];      /* 0x54: context of the hash functions */
    SaveDigest digest;  /* 0xac: digest of the block read back */
} CardSave;

static CardSave data_02134984 = { 0 };

s32 func_arm9_02029D18(void);
void func_arm9_02029D50(void);
u16 func_arm9_02029D8C(void);
s32 func_arm9_02029DA4(void);
void func_arm9_02029DDC(void);
void func_arm9_02029E30(void);
void func_arm9_0202A0E8(void);
void func_arm9_0202A2D4(void);
s32 func_arm9_0202A2FC(void);
s32 func_arm9_0202A390(u32 offset, void *buffer, u32 size);
s32 func_arm9_0202A400(u32 offset, void *buffer, u32 size);
s32 func_arm9_0202A478(u32 offset, void *buffer, u32 size);
s32 func_arm9_0202A4E8(u32 offset, void *buffer, u32 size);

/* 0x020297D0 */
void func_arm9_020297D0(u8 *p, const void *v)
{
    u32 k;

    k = sub_0201db5c(v);
    sub_02007528(p + 0x10, 0, 8);
    if (k > 7) {
        sub_0201dc40(p + 0x10, v, 7);
    } else {
        sub_0201db78(p + 0x10, v);
    }
}

/* 0x0202981C */
s32 func_arm9_0202981C(s32 a, SaveHead *q)
{
    s32 r;
    CardSave *g = &data_02134984;

    g->id = q->id;
    if (sub_0200eb7c() == 0) {
        sub_0200f6ac();
    }
    if (func_arm9_02029D18() == 0) {
        data_02134984.status = -1;
        data_02134984.error = 1;
        return 0;
    }
    sub_0200eb18((u16)data_02134984.lockId);
    data_02134984.type = a;
    r = sub_0200f20c(a);
    if (r == 0) {
        data_02134984.status = -1;
        data_02134984.error = 2;
        data_02134984.result = sub_0200eb68();
    } else {
        data_02134984.status = 1;
        data_02134984.error = 0;
        switch (data_02134984.type) {
        case 0x901:
        case 0xd01:
        case 0x1001:
            data_02134984.read = func_arm9_0202A390;
            data_02134984.write = func_arm9_0202A400;
            break;
        case 0x1202:
            data_02134984.read = func_arm9_0202A478;
            data_02134984.write = func_arm9_0202A4E8;
            break;
        case 0:
        default:
            data_02134984.read = 0;
            data_02134984.write = 0;
            break;
        }
    }
    sub_0200eb08((u16)data_02134984.lockId);
    return r;
}

/* 0x02029994 */
void func_arm9_02029994(void) {
    s32 v = data_02134984.status;
    if (v <= 2) {
        return;
    }
    switch (v) {
    case 3:
        func_arm9_02029E30();
        return;
    case 4:
        func_arm9_0202A0E8();
        return;
    default:
        data_02134984.status = -1;
        data_02134984.error = 11;
        return;
    }
}

/* 0x020299E4 */
s32 func_arm9_020299E4(void)
{
    if (data_02134984.status != 1) {
        return 0;
    }
    return sub_0200f354();
}

/* 0x02029A08 */
s32 func_arm9_02029A08(void *a, s32 b) {
    s32 r5;
    u32 r6;
    u32 x;
    u32 y;
    if (data_02134984.status != 1) {
        return 0;
    }
    r6 = sub_0200f37c();
    r5 = sub_0200f354();
    if (((u32)a & 3) != 0) {
        data_02134984.status = -1;
        data_02134984.error = 3;
        return 0;
    }
    if ((b & (r5 - 1)) != 0) {
        data_02134984.status = -1;
        data_02134984.error = 3;
        return 0;
    }
    data_02134984.buffer = a;
    data_02134984.slotSize = b;
    x = (u32)b / (u32)r5;
    y = r6 / (u32)r5;
    if (x > y) {
        data_02134984.status = -1;
        data_02134984.error = 8;
        return 0;
    }
    data_02134984.slots = y / x;
    data_02134984.status = 2;
    data_02134984.error = 0;
    return 1;
}

/* 0x02029AFC */
s32 func_arm9_02029AFC(void)
{
    return data_02134984.error;
}

/* 0x02029B0C */
s32 func_arm9_02029B0C(void)
{
    switch (data_02134984.error) {
    case 0:
    case 8:
    case 9:
    case 10:
    case 11:
        break;
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
        data_02134984.status = 0;
        data_02134984.error = 0;
        break;
    case 6:
    case 7:
        data_02134984.status = 2;
        data_02134984.error = 0;
        break;
    }
    return data_02134984.status;
}

/* 0x02029B80 */
s32 func_arm9_02029B80(void)
{
    return data_02134984.status == 2;
}

/* 0x02029B9C */
s32 func_arm9_02029B9C(void *a, s32 b)
{
    if (data_02134984.status != 2) {
        return 0;
    }
    data_02134984.status = 3;
    data_02134984.data = a;
    data_02134984.size = b;
    data_02134984.state = 2;
    data_02134984.next = 0;
    sub_02007478(0, data_02134984.buffer, data_02134984.slotSize);
    return 1;
}

/* 0x02029BEC */
s32 func_arm9_02029BEC(void *a, s32 b)
{
    if (data_02134984.status != 2) {
        return 0;
    }
    data_02134984.status = 4;
    data_02134984.data = a;
    data_02134984.size = b;
    data_02134984.state = 7;
    data_02134984.next = 0;
    sub_02007478(0, data_02134984.buffer, data_02134984.slotSize);
    sub_0200748c(data_02134984.data, data_02134984.buffer, b);
    return 1;
}

/* 0x02029C54 */
s32 func_arm9_02029C54(void) {
    if (data_02134984.status != 2) {
        return 0;
    }
    data_02134984.status = 4;
    data_02134984.state = 0xa;
    data_02134984.next = 0;
    sub_02007478(-1, data_02134984.buffer, data_02134984.slotSize);
    return 1;
}

/* 0x02029CA0 */
s32 func_arm9_02029CA0(void)
{
    s32 v = data_02134984.status;
    if (v == 2) {
        return 1;
    }
    if (v == -1) {
        return 1;
    }
    return 0;
}

/* 0x02029CCC */
void func_arm9_02029CCC(void)
{
    data_02134984.status = 0;
    data_02134984.error = 0;
    data_02134984.result = 0;
    data_02134984.type = 0;
    data_02134984.lockId = 0;
    data_02134984.read = 0;
    data_02134984.write = 0;
    data_02134984.buffer = 0;
    data_02134984.slotSize = 0;
    data_02134984.data = 0;
    data_02134984.size = 0;
    data_02134984.current = -1;
    data_02134984.state = 0;
    data_02134984.next = 0;
}

/* 0x02029D18 */
s32 func_arm9_02029D18(void)
{
    s32 r;
    func_arm9_02029D50();
    r = sub_02003c48();
    if (r == -3) {
        data_02134984.lockId = 0;
        return 0;
    }
    data_02134984.lockId = r;
    return 1;
}

/* 0x02029D50 */
void func_arm9_02029D50(void)
{
    s32 v = data_02134984.lockId;
    if (v != -3 && v != 0) {
        sub_02003ca0(v);
    }
    data_02134984.lockId = 0;
}

/* 0x02029D8C */
u16 func_arm9_02029D8C(void) {
    return data_02134984.lockId;
}

/* 0x02029DA4 */
s32 func_arm9_02029DA4(void)
{
    s32 r = sub_0200f200();
    if (r != 0) {
        data_02134984.result = sub_0200eb68();
        sub_0200eb08(data_02134984.lockId);
    }
    return r;
}

/* 0x02029DDC */
void func_arm9_02029DDC(void)
{
    data_02134984.status = -1;
    switch (data_02134984.error) {
    case 4:
        data_02134984.error = 0xa;
        break;
    case 0:
    case 1:
    case 2:
    case 3:
    case 5:
    default:
        data_02134984.error = 0xb;
        break;
    }
}

/* 0x02029E30 */
void func_arm9_02029E30(void)
{
    switch (data_02134984.state) {
    case 2:
        if (data_02134984.current != -1) {
            data_02134984.state = 5;
            break;
        }
        func_arm9_0202A2D4();
        break;
    case 3:
        if (data_02134984.result == 0) {
            s32 i;
            s32 flag;
            u32 *p;
            s32 r0;
            p = data_02134984.buffer;
            flag = 1;
            for (i = 0; i < 2; i++) {
                if (p[4 + i] != data_02134984.id.w[i]) {
                    flag = 0;
                    break;
                }
            }
            if (flag != 0) {
                if (data_02134984.count < (s32)p[6]) {
                    data_02134984.found = data_02134984.index - 1;
                    data_02134984.count = p[6];
                }
            }
            r0 = func_arm9_0202A2FC();
            switch (r0) {
            case -1:
                data_02134984.status= -1;
                data_02134984.error= 9;
                break;
            case 0:
                if (data_02134984.found > -1) {
                    data_02134984.state = 2;
                    data_02134984.current = data_02134984.count;
                } else {
                    data_02134984.status= -1;
                    data_02134984.error= 6;
                }
                break;
            case 1:
                break;
            }
        } else {
            func_arm9_02029DDC();
        }
        break;
    case 5: {
        u32 r4;
        u32 block;
        s32 r0;
        r4 = data_02134984.slotSize;
        block = data_02134984.current % data_02134984.slots;
        r0 = data_02134984.read(block * r4, data_02134984.buffer, r4);
        data_02134984.error= r0;
        if (r0 != 0) {
            data_02134984.status= -1;
            data_02134984.state = 0;
        } else {
            data_02134984.state = 1;
            data_02134984.next = 6;
        }
        break;
    }
    case 6:
        if (data_02134984.result == 0) {
            u32 *p;
            s32 flag;
            s32 i;
            p = data_02134984.buffer;
            data_02134984.digest = *(SaveDigest *)p;
            flag = 0;
            for (i = 0; i < 4; i++) {
                p[i] = 0;
            }
            sub_0200bdd8(data_02134984.hash);
            sub_0200bce4(data_02134984.hash, data_02134984.buffer, data_02134984.size);
            sub_0200bc20(p, data_02134984.hash);
            for (i = 0; i < 4; i++) {
                if (p[i] != data_02134984.digest.w[i]) {
                    flag = 1;
                    break;
                }
            }
            if (flag != 0) {
                data_02134984.status= -1;
                data_02134984.error= 7;
            } else {
                sub_0200748c(data_02134984.buffer, data_02134984.data, data_02134984.size);
                data_02134984.status= 2;
                data_02134984.error= 0;
            }
        } else {
            func_arm9_02029DDC();
        }
        data_02134984.state = 0;
        data_02134984.next = 0;
        data_02134984.data = 0;
        data_02134984.size = 0;
        break;
    case 1:
        if (func_arm9_02029DA4() != 0) {
            data_02134984.state = data_02134984.next;
        }
        break;
    default:
        break;
    }
}

/* 0x0202A0E8 */
void func_arm9_0202A0E8(void)
{
    u32 *p;
    u32 r;
    s32 n;
    s32 i;

    switch (data_02134984.state) {
    case 10:
        n = data_02134984.slotSize;
        {u32 q = ((u32)data_02134984.current % data_02134984.slots); r = q * n;}
        data_02134984.error = data_02134984.write(r, data_02134984.buffer, n);
        if (data_02134984.error != 0) {
            data_02134984.status = -1;
            data_02134984.state = 0;
        } else {
            data_02134984.state = 1;
            data_02134984.next = 9;
        }
        if (data_02134984.current > -1) {
            data_02134984.current = data_02134984.current - 1;
        }
        return;
    case 7:
    case 8:
        p = data_02134984.buffer;
        n = data_02134984.current;
        if (n == -1) {
            data_02134984.current = p[6];
        } else {
            data_02134984.current = n + 1;
            p[6] = n + 1;
        }
        {u32 q = ((u32)data_02134984.current % data_02134984.slots); r = q * data_02134984.slotSize;}
        i = 0;
        do {
            p[i] = 0;
            i = i + 1;
        } while (i < 4);
        sub_0200bdd8(data_02134984.hash);
        sub_0200bce4(data_02134984.hash, data_02134984.buffer, data_02134984.size);
        sub_0200bc20(p, data_02134984.hash);
        data_02134984.error = data_02134984.write(r, data_02134984.buffer, data_02134984.slotSize);
        if (data_02134984.error != 0) {
            data_02134984.status = -1;
            data_02134984.state = 0;
            return;
        }
        data_02134984.state = 1;
        data_02134984.next = 9;
        return;
    case 9:
        if (data_02134984.result == 0) {
            data_02134984.status = 2;
            data_02134984.error= 0;
        } else {
            func_arm9_02029DDC();
        }
        data_02134984.state = 0;
        data_02134984.next = 0;
        data_02134984.data = 0;
        data_02134984.size = 0;
        return;
    case 1:
        if (func_arm9_02029DA4() != 0) {
            data_02134984.state = data_02134984.next;
        }
        return;
    case 0:
        return;
    case 2:
        return;
    case 3:
        return;
    case 4:
        return;
    case 5:
        return;
    case 6:
        return;
    }
}

/* 0x0202A2D4 */
void func_arm9_0202A2D4(void) {
    CardSave *p = &data_02134984;
    p->index = 0;
    p->found = -1;
    p->count = -1;
    func_arm9_0202A2FC();
}

/* 0x0202A2FC */
s32 func_arm9_0202A2FC(void)
{
    u32 i = data_02134984.index;
    s32 r;
    if (i < data_02134984.slots) {
        data_02134984.offset = i * data_02134984.slotSize;
        data_02134984.index = i + 1;
        r = data_02134984.read(data_02134984.offset, data_02134984.buffer, 0x20);
        data_02134984.error = r;
        if (r != 0) {
            data_02134984.status = -1;
            return -1;
        }
        data_02134984.state = 1;
        data_02134984.next = 3;
        return 1;
    }
    return 0;
}

/* 0x0202A370 */
s32 func_arm9_0202A370(void)
{
    return data_02134984.current == -1;
}

/* 0x0202A390 */
s32 func_arm9_0202A390(u32 offset, void *buffer, u32 size)
{
    u8 r = sub_0200f390();
    if (r != 1) {
        return 4;
    }
    sub_0200eb18(func_arm9_02029D8C());
    sub_0200f3a4(offset, (u32)buffer, size, 0, 0, 1, 6, 1, 0);
    return 0;
}

/* 0x0202A400 */
s32 func_arm9_0202A400(u32 offset, void *buffer, u32 size)
{
    u8 r = sub_0200f390();
    if (r != 1) {
        return 4;
    }
    sub_0200eb18(func_arm9_02029D8C());
    sub_0200f3a4((u32)buffer, offset, size, 0, 0, 1, 8, 10, 2);
    return 0;
}

/* 0x0202A478 */
s32 func_arm9_0202A478(u32 offset, void *buffer, u32 size)
{
    u8 r = sub_0200f390();
    if (r != 2) {
        return 5;
    }
    sub_0200eb18(func_arm9_02029D8C());
    sub_0200f3a4(offset, (u32)buffer, size, 0, 0, 1, 6, 1, 0);
    return 0;
}

/* 0x0202A4E8 */
s32 func_arm9_0202A4E8(u32 offset, void *buffer, u32 size)
{
    u8 r = sub_0200f390();
    if (r != 2) {
        return 5;
    }
    sub_0200eb18(func_arm9_02029D8C());
    sub_0200f3a4((u32)buffer, offset, size, 0, 0, 1, 7, 10, 2);
    return 0;
}

/* 0x0202A560 */
s32 func_arm9_0202A560(void)
{
    return 0x18d;
}
