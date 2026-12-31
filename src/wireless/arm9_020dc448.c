/* Merged source file: arm9 0x020DC448-0x020DD26C, 33 functions, with the file's own variable.
 * Helpers of the wireless session: the transfer of large blocks in parts of 0x40 bytes, the friend list in the save data
 * (over the library DWC), the names of the players and the receive buffer of a session.
 *   .bss 0x021FA878-0x021FA87C
 * The border at 020DC448 comes from the data: this variable of 4 bytes stands behind the 0x40 bytes of 021FA838. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/globals.h"
#include "shared/structs_h.h"
#include "shared/heap.h"

/* The running transfer: the block that goes out and the place for the block that comes in */
typedef struct WirelessTransfer {
    u8 id;
    s32 tag;                /* 0x04: -1 = nothing to send */
    u32 size;               /* 0x08 */
    u32 partSize;           /* 0x0c */
    u32 offset;             /* 0x10 */
    u32 partCount;          /* 0x14 */
    u32 partIndex;          /* 0x18: parts sent */
    const u8 *src;          /* 0x1c: next part */
    u32 dstSize;            /* 0x20 */
    u32 lastIndex;          /* 0x24: last part received */
    u8 *dst;                /* 0x28 */
    void (*done)(u32 id, s32 tag, u32 total);   /* 0x2c: called when a block is complete */
    u8 error;               /* 0x30: 0, 2 = block too large, 3 = a part is missing */
} WirelessTransfer;         /* 0x34 */

/* ---- functions of this file ---- */

void func_arm9_020DC448(u8 id);
void func_arm9_020DC478(void);
void func_arm9_020DC4A4(void);
void func_arm9_020DC4EC(void);
s32 func_arm9_020DC528(const void *src, s32 size, s32 tag);
void func_arm9_020DC5A4(void *dst, u32 size, void (*done)(u32 id, s32 tag, u32 total));
s32 func_arm9_020DC5D0(void *packet, s32 step, const void *name);
s32 func_arm9_020DC72C(const void *packet);
s32 func_arm9_020DC81C(void);
void func_arm9_020DC844(void *roster);
s32 func_arm9_020DC860(const FriendRoster *roster);
s32 func_arm9_020DC86C(void *roster, s32 force);
s32 func_arm9_020DC8F0(void *roster);
s32 func_arm9_020DC928(void *roster);
s32 func_arm9_020DC960(void *roster);
s32 func_arm9_020DC9B0(void *roster);
unsigned long long func_arm9_020DC9F8(void *roster);
s32 func_arm9_020DCA24(void *roster, void *data);
s32 func_arm9_020DCA74(void *roster);
s32 func_arm9_020DCA88(void *roster, s32 i, void *name);
s32 func_arm9_020DCAC8(void *roster, unsigned long long code);
s32 func_arm9_020DCBB0(void *roster, FriendData data, void *name);
s32 func_arm9_020DCD58(void *roster, unsigned long long code, void *name);
void func_arm9_020DCDE4(void *roster, s32 i);
s32 func_arm9_020DCE94(void *roster, s32 i);
void func_arm9_020DCF18(void *roster);
void func_arm9_020DD0AC(FriendName *name, const void *text, u8 length, u8 kind);
void func_arm9_020DD0F8(const void *src, void *dst);
s32 func_arm9_020DD108(FriendName a, FriendName b);
void func_arm9_020DD19C(void *state, u32 size);
void func_arm9_020DD21C(void *state);
void *func_arm9_020DD25C(void *state);
s32 func_arm9_020DD264(void *state);

/* ---- variables ---- */

static WirelessTransfer *D_021FA878;

/* 0x020DC448 */
void func_arm9_020DC448(u8 id)
{
    WirelessTransfer *p = sub_020dbda0(0x34, 0x20);

    D_021FA878 = p;
    p->id = id;
    func_arm9_020DC4A4();
    func_arm9_020DC4EC();
}

/* 0x020DC478 */
void func_arm9_020DC478(void)
{
    if (D_021FA878 == 0) {
        return;
    }
    sub_020dbe10(D_021FA878);
    D_021FA878 = 0;
}

/* 0x020DC4A4 */
void func_arm9_020DC4A4(void)
{
    WirelessTransfer *p = D_021FA878;
    u32 ok = (p != 0);

    if (!ok) {
        return;
    }
    p->tag = -1;
    p->size = 0;
    p->partSize = 0;
    p->offset = 0;
    p->partCount = 0;
    p->partIndex = 0;
    p->src = 0;
}

/* 0x020DC4EC */
void func_arm9_020DC4EC(void)
{
    WirelessTransfer *p = D_021FA878;
    u32 ok = (p != 0);

    if (!ok) {
        return;
    }
    p->dstSize = 0;
    p->dst = 0;
    p->lastIndex = 0;
    p->done = 0;
    p->error = 0;
}

/* 0x020DC528 */
s32 func_arm9_020DC528(const void *src, s32 size, s32 tag)
{
    WirelessTransfer *p = D_021FA878;
    u32 ok = (p != 0);

    if (!ok) {
        return 0;
    }
    if (p->tag != -1) {
        return 0;
    }
    p->tag = tag;
    p->size = size;
    p->partSize = 0x40;
    p->offset = 0;
    p->partCount = ((u32)size + 0x3f) >> 6;
    p->partIndex = 0;
    if (p->partCount == 1) {
        p->partSize = size;
    }
    p->src = src;
    return 1;
}

/* 0x020DC5A4 */
void func_arm9_020DC5A4(void *dst, u32 size, void (*done)(u32 id, s32 tag, u32 total))
{
    WirelessTransfer *p = D_021FA878;
    u32 ok = (p != 0);

    if (ok) {
        p->dstSize = size;
        p->dst = dst;
        p->done = done;
    }
}

/* 0x020DC5D0 */
s32 func_arm9_020DC5D0(void *packet, s32 step, const void *name)
{
    WirelessPacket *out = packet;
    s32 r;
    s32 ready;
    WirelessTransfer *p;
    u32 n;
    u32 ok;

    r = 1;
    p = D_021FA878;
    ready = 0;
    ok = (p != 0);
    if (!ok) {
        return 0;
    }
    out->step = step;
    if (name != 0) {
        func_arm9_020DD0F8(name, &out->name);
    }
    if (D_021FA878->done != 0) {
        ready = 1;
    }
    if (p->tag == -1) {
        out->id = D_021FA878->id;
        out->tag = -1;
        out->offset = 0;
        out->size = 0;
        sub_02007528(out->data, 0, 0x40);
        out->ready = ready;
        r = 0;
    } else {
        p->partIndex = p->partIndex + 1;
        out->id = D_021FA878->id;
        out->tag = p->tag;
        out->offset = p->offset;
        out->size = p->partSize;
        out->total = p->size;
        sub_020075bc(p->src, out->data, p->partSize);
        out->ready = ready;
        out->index = p->partIndex;
        p->src = p->src + p->partSize;
        p->offset = p->offset + p->partSize;
        n = p->partIndex;
        n = n + 1;
        if (n < p->partCount) {
            p->partSize = 0x40;
        } else if (n == p->partCount) {
            n = p->size & 0x3f;
            if (n == 0) {
                n = 0x40;
            }
            p->partSize = n;
        } else if (n > p->partCount) {
            func_arm9_020DC4A4();
        }
    }
    return r;
}

/* 0x020DC72C */
s32 func_arm9_020DC72C(const void *packet)
{
    const WirelessPacket *in = packet;
    WirelessTransfer *p = D_021FA878;
    s32 ret = 0;
    u32 ok = (p != 0);
    u32 dstSize;
    u8 *dst;
    void (*done)(u32 id, s32 tag, u32 total);

    if (ok == 0) {
        return 0;
    }
    if (in->tag == -1) {
        return 0;
    }
    p->error = 0;
    dstSize = p->dstSize;
    if (dstSize == 0 || (dst = p->dst) == 0) {
        return 0;
    }
    if (in->total > dstSize) {
        p->error = 2;
        return 0;
    }
    if (p->lastIndex + 1 != in->index) {
        p->error = 3;
        return 0;
    }
    sub_020075bc(in->data, dst + in->offset, in->size);
    p->lastIndex = in->index;
    if (in->total == in->size + in->offset) {
        done = p->done;
        if (done != 0) {
            done(in->id, in->tag, in->total);
        }
        p->lastIndex = 0;
        ret = 1;
    }
    return ret;
}

/* 0x020DC81C */
s32 func_arm9_020DC81C(void)
{
    WirelessTransfer *p = D_021FA878;
    u32 ok = (p != 0);

    if (ok == 0) { return 0; }
    return p->error;
}

/* 0x020DC844 */
void func_arm9_020DC844(void *roster)
{
    func_arm9_020DC86C(roster, 1);
    func_arm9_020DC9B0(roster);
}

/* 0x020DC860 */
s32 func_arm9_020DC860(const FriendRoster *roster)
{
    return sub_02096f40(roster->user);
}

/* 0x020DC86C */
s32 func_arm9_020DC86C(void *roster, s32 force)
{
    FriendRoster *r = roster;

    if (func_arm9_020DC860(r) == 1 && force == 0) {
        sub_02096a8c(r->user);
        return 0;
    }
    sub_02096f84(r->user, 0x41335645);          /* 'A3VE', the game code */
    sub_02096a8c(r->user);
    sub_02007528(r->friends, 0, 0xc0);
    sub_02007528(r->names, 0, 0x100);
    r->changed = 0;
    sub_02007528(r->unk201, 0, 0xf);
    return 1;
}

/* 0x020DC8F0 */
s32 func_arm9_020DC8F0(void *roster)
{
    FriendRoster *r = roster;

    if (func_arm9_020DC860(r) == 0) {
        func_arm9_020DC86C(r, 0);
    }
    return sub_02096f10(r->user) == 0;
}

/* 0x020DC928 */
s32 func_arm9_020DC928(void *roster)
{
    FriendRoster *r = roster;

    if (func_arm9_020DC860(r) == 0) {
        func_arm9_020DC86C(r, 0);
    }
    return sub_02096ea8(r->user) == 1;
}

/* 0x020DC960 */
s32 func_arm9_020DC960(void *roster)
{
    FriendRoster *r = roster;
    s32 dirty = sub_02096e44(r->user);

    if (dirty == 0) {
        if (func_arm9_020DC860(r) == 0) {
            func_arm9_020DC86C(r, 0);
        }
    }
    if (dirty == 1) {
        return 1;
    }
    return r->changed != 0;
}

/* 0x020DC9B0 */
s32 func_arm9_020DC9B0(void *roster)
{
    FriendRoster *r = roster;

    if (sub_02096e44(r->user) == 0 && func_arm9_020DC860(r) == 0) {
        func_arm9_020DC86C(r, 0);
    }
    sub_02096e20(r->user);
    r->changed = 0;
    return 1;
}

/* 0x020DC9F8 */
unsigned long long func_arm9_020DC9F8(void *roster)
{
    FriendRoster *r = roster;

    if (func_arm9_020DC860(r) == 0) {
        func_arm9_020DC86C(r, 0);
    }
    return sub_02096d20(r->user);
}

/* 0x020DCA24 */
s32 func_arm9_020DCA24(void *roster, void *data)
{
    FriendRoster *r = roster;

    if (sub_02096e44(r->user) == 0) {
        if (func_arm9_020DC860(r) == 0) {
            func_arm9_020DC86C(r, 0);
        }
    }
    sub_02096c84(r->user, data);
    sub_02096f9c(data);
    return 1;
}

/* 0x020DCA74 */
s32 func_arm9_020DCA74(void *roster)
{
    FriendRoster *r = roster;

    return sub_0209fc90(r->friends, 0x10);
}

/* 0x020DCA88 */
s32 func_arm9_020DCA88(void *roster, s32 i, void *name)
{
    FriendRoster *r = roster;

    if (name == 0) {
        return 0;
    }
    if (i < 0 || i >= 0x10) {
        return 0;
    }
    func_arm9_020DD0F8(&r->names[i], name);
    return 1;
}

/* 0x020DCAC8 */
s32 func_arm9_020DCAC8(void *roster, unsigned long long code)
{
    unsigned long long own = func_arm9_020DC9F8(roster);
    FriendRoster *r = roster;
    FriendData data;
    s32 i;
    s32 n;

    if (own != 0) {
        if (code == own) {
            return -5;
        }
    }
    if (sub_02097370(r->user, code) == 0) {
        return -4;
    }
    n = 0;
    sub_02096ce4(&data, code);
    if (sub_02096f9c(&data) == 0) {
        return -3;
    }
    for (i = 0; i < 16; i++) {
        if (sub_02096f9c(&r->friends[i]) != 0) {
            n++;
            if (sub_02096b30(&r->friends[i], &data) == 1) {
                return -1;
            }
        }
    }
    if (n == 16) {
        return -2;
    }
    return 0;
}

/* 0x020DCBB0 */
s32 func_arm9_020DCBB0(void *roster, FriendData data, void *name)
{
    FriendRoster *r = roster;
    s32 free = -1;
    s32 i;
    FriendData *friend;

    if (sub_02096f9c(&data) == 0) {
        return -3;
    }
    friend = r->friends;
    for (i = 0; i < 16; i++, friend++) {
        if (sub_02096f9c(friend) != 0) {
            if (sub_02096b30(friend, &data) == 1) {
                if (name != 0) {
                    if (func_arm9_020DD108(*(FriendName *)name, r->names[i]) == 0) {
                        func_arm9_020DD0F8(name, &r->names[i]);
                        r->changed = 1;
                    }
                }
                return -1;
            }
        } else {
            if (free == -1) {
                free = i;
            }
        }
    }
    if (free != -1) {
        sub_020075bc(&data, &r->friends[free], 0xc);
        if (name != 0) {
            func_arm9_020DD0F8(name, &r->names[free]);
        } else {
            sub_02007528(&r->names[free], 0, 0x10);
        }
        r->changed = 1;
        return free;
    }
    return -2;
}

/* 0x020DCD58 */
s32 func_arm9_020DCD58(void *roster, unsigned long long code, void *name)
{
    unsigned long long own = func_arm9_020DC9F8(roster);
    FriendData data;

    if (own != 0) {
        if (code == own) {
            return -5;
        }
    }
    if (sub_02097370(roster, code) == 0) {
        return -4;
    }
    sub_02096ce4(&data, code);
    return func_arm9_020DCBB0(roster, data, name);
}

/* 0x020DCDE4: takes entry i out, the ones behind it move up. Raw offsets of the FriendRoster as in the matched file: with
 * friends[i] the compiler computes i * 0xc once, the ROM does it for the first call (020DCE04) and again for the loop (020DCE1C) */
void func_arm9_020DCDE4(void *roster, s32 i)
{
    u8 *o = roster;
    u8 *names;
    u8 *friends;
    u8 *friend;
    u8 *name;
    s32 n;

    if (i < 0) {
        return;
    }
    if (i >= 16) {
        return;
    }
    sub_0209fb64((FriendData *)(o + 0x40) + i);
    if (i < 15) {
        friends = o + 0x40;
        friend = friends + i * 0xc;
        names = o + 0x100;
        name = names + i * 0x10;
        do {
            n = i + 1;
            sub_020075bc(friends + n * 0xc, friend, 0xc);
            sub_020075bc(names + n * 0x10, name, 0x10);
            i++;
            friend += 0xc;
            name += 0x10;
        } while (i < 15);
    }
    sub_0209fb64(o + 0x40 + i * 0xc);
    sub_02007528(o + 0x100 + i * 0x10, 0, 0x10);
    o[0x200] = 1;
}

/* 0x020DCE94 */
s32 func_arm9_020DCE94(void *roster, s32 i)
{
    FriendRoster *r = roster;
    s32 kind = -1;

    if (i < 0 || i >= 16) {
        return -1;
    }
    switch (sub_02097440(&r->friends[i])) {
    case 0:
        kind = 0;
        break;
    case 1:
        kind = 1;
        break;
    case 2:
        kind = 2;
        break;
    case 3:
        if (sub_0209744c(&r->friends[i]) != 0) {
            kind = 4;
        } else {
            kind = 3;
        }
        break;
    }
    return kind;
}

/* 0x020DCF18: closes the gaps in the list and takes the player's own entry out.
 * ERROR OF THE ORIGINAL: the inner loop tests entry i again and not entry k (the ROM hands over the same register, 020DCFB4),
 * and i is free there, so no entry is ever moved. */
void func_arm9_020DCF18(void *roster)
{
    FriendRoster *r = roster;
    FriendData *friends;
    FriendData own;
    s32 i;
    s32 k;
    s32 done;
    FriendData *friend;
    FriendName *name;
    FriendData *test;
    FriendData *dst;
    FriendName *dstName;

    i = 0;
    friend = r->friends;
    name = r->names;
    do {
        if (sub_02096f9c(friend) == 0) {
            sub_02007528(name, 0, 0x10);
        }
        i++;
        friend++;
        name++;
    } while (i < 0x10);
    done = 0;
    i = 0;
    dstName = r->names;
    test = r->friends;
    dst = r->friends;
    friends = r->friends;
    while (i < 0x10 && !done) {
        if (sub_02096f9c(test) == 0) {
            for (k = i + 1; k < 0x10; k++) {
                if (sub_02096f9c(test) == 1) {
                    sub_020075bc(&friends[k], dst, 0xc);
                    name = &r->names[k];
                    sub_020075bc(name, dstName, 0x10);
                    sub_02007528(name, 0, 0x10);
                    r->changed = 1;
                    k = 0x11;
                }
            }
            if (k == 0x10) {
                done = 1;
            }
        }
        test++;
        dst++;
        dstName++;
        i++;
    }
    func_arm9_020DCA24(r, &own);
    i = 0;
    do {
        if (sub_02096b30(&r->friends[i], &own) == 1) {
            func_arm9_020DCDE4(r, i);
            i = 0x10;
            r->changed = 1;
        }
        i++;
    } while (i < 0x10);
}

/* 0x020DD0AC */
void func_arm9_020DD0AC(FriendName *name, const void *text, u8 length, u8 kind)
{
    sub_02007528(name, 0, 0x10);
    if (length > 7) {
        length = 7;
    }
    name->kind = kind;
    name->length = length;
    if (name->length == 0) {
        return;
    }
    sub_020075bc(text, name->text, name->length * 2);
}

/* 0x020DD0F8 */
void func_arm9_020DD0F8(const void *src, void *dst)
{
    sub_020075bc(src, dst, 0x10);
}

/* 0x020DD108 */
s32 func_arm9_020DD108(FriendName a, FriendName b)
{
    s32 i;

    if (a.length != b.length) {
        return 0;
    }
    if (a.kind != b.kind) {
        return 0;
    }
    for (i = 0; i < a.length; i++) {
        if (a.text[i] != b.text[i]) {
            return 0;
        }
    }
    return 1;
}

/* 0x020DD19C */
void func_arm9_020DD19C(void *state, u32 size)
{
    WirelessState *s = state;

    if (s->buffer != 0) {
        func_arm9_020DD21C(s);
    }
    s->bufferSize = size;
    if (s->bufferSize > 0) {
        s->buffer = HeapAlloc(s->bufferSize, 4);
    }
}

/* 0x020DD21C */
void func_arm9_020DD21C(void *state)
{
    WirelessState *s = state;
    void *buffer = s->buffer;

    if (buffer != 0) {
        HeapFree(buffer);
        s->buffer = 0;
        s->bufferSize = 0;
    }
}

/* 0x020DD25C */
void *func_arm9_020DD25C(void *state)
{
    WirelessState *s = state;

    return s->buffer;
}

/* 0x020DD264 */
s32 func_arm9_020DD264(void *state)
{
    WirelessState *s = state;

    return s->bufferSize;
}
