/* Merged source file: arm9 0x020DE564-0x020DF9C0, 37 functions, with the file's own data.
 * The session over local wireless (helper WH of the SDK): offering a session, searching for one, joining, and the packets
 * between the consoles. 020DE564 hands out the table of its functions. At the end the two ways between the letters of the
 * game and Unicode.
 *   .rodata 0x0211C094-0x0211C3A0, .data 0x0212F914-0x0212F954, .bss 0x021FA888-0x021FA88C
 * Compiler 2.0/sp1p5. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/globals_h.h"
#include "shared/structs_h.h"

/* What a console tells about itself in its beacon (user game info) */
typedef struct LocalInfo {
    FriendName name;
    u8 count;               /* 0x10: other consoles in its session */
    u8 ownAid;              /* 0x11: 0xff = not connected */
    u8 partnerAid;          /* 0x12: 0xff = none */
    u8 id;                  /* 0x13: WirelessState.id */
    s32 key;                /* 0x14: WirelessState.key */
    u8 unk18[8];
    u8 info[0x40];          /* 0x20 */
} LocalInfo;                /* 0x60 */

/* WMBssDesc */
typedef struct BssDesc {
    u16 length;
    u16 rssi;
    u8 bssid[6];            /* 0x04 */
    u8 unkA[0x32];
    u16 gameInfoLength;     /* 0x3c */
    u8 unk3E[0xc];
    u8 userGameInfoLength;  /* 0x4a */
    u8 unk4B[5];
    LocalInfo info;         /* 0x50 */
    u8 unkB0[0x10];
} BssDesc;                  /* 0xc0 */

/* A console that the search has found */
typedef struct LocalUnit {
    BssDesc desc;
    u8 timer;               /* 0xc0: updates until it is dropped; 0 = free */
    u8 unkC1[0xf];
} LocalUnit;                /* 0xd0 */

typedef union SendBuffer {
    WirelessPacket packet;
    u8 bytes[0x100];
} SendBuffer;

typedef union RecvBuffer {
    WirelessPacket packets[2];
    u8 bytes[0x100];
} RecvBuffer;

/* Work object of this kind of session. The three buffers that go to the library WM are aligned to 32 bytes, as the SDK asks
 * for. The layout shows it: tgid (2 bytes) is followed by own at 0x20, cur (ends at 0x3c8) by send at 0x3e0, and the size is
 * 0x640 although the last field ends at 0x628 */
typedef struct LocalWork {
    u16 tgid;
    LocalInfo own __attribute__((aligned(32)));     /* 0x020 */
    LocalUnit units[4];     /* 0x080 */
    s32 changed;            /* 0x3c0: the list of units is new */
    s32 cur;                /* 0x3c4: unit to join */
    SendBuffer send __attribute__((aligned(32)));   /* 0x3e0 */
    RecvBuffer recv __attribute__((aligned(32)));   /* 0x4e0 */
    s32 received[16];       /* 0x5e0: 1 = the packet of this console is new */
    s32 notSent;            /* 0x620: 1 = 020DBB4C took no packet, the same one goes out again */
    s32 key;                /* 0x624: WirelessState.key */
} LocalWork;                /* 0x640 */

typedef struct Letter {
    u16 game;
    u16 unicode;
} Letter;

/* ---- functions of this file ---- */

const void *func_arm9_020DE564(void);
WirelessPacket *func_arm9_020DE570(s32 i);
WirelessPacket *func_arm9_020DE5A4(void);
u8 func_arm9_020DE5B8(void);
void func_arm9_020DE610(void);
void func_arm9_020DE614(void);
void func_arm9_020DE618(BssDesc *desc);
void func_arm9_020DE6F0(WirelessState *state);
void func_arm9_020DEC1C(WirelessState *state);
s32 func_arm9_020DEC40(WirelessState *state, void *text, s32 length);
s32 func_arm9_020DEC7C(WirelessState *state, void *name);
s32 func_arm9_020DEC94(WirelessState *state, s32 command, s32 value);
s32 func_arm9_020DEEDC(WirelessState *state, s32 what);
s32 func_arm9_020DEFF4(WirelessState *state);
s32 func_arm9_020DF05C(WirelessState *state);
void func_arm9_020DF0DC(WirelessState *state, const void *src, s32 size);
s32 func_arm9_020DF14C(WirelessState *state);
u32 func_arm9_020DF1EC(WirelessState *state, s32 i, void *out);
void func_arm9_020DF2F4(WirelessState *state, void *done);
s32 func_arm9_020DF324(WirelessState *state, const void *data, s32 size, s32 tag);
u32 func_arm9_020DF33C(WirelessState *state);
void func_arm9_020DF35C(void);
void func_arm9_020DF4E8(WirelessState *state);
void func_arm9_020DF518(s32 i);
s32 func_arm9_020DF5B4(BssDesc *desc);
void func_arm9_020DF638(LocalUnit *unit, BssDesc *desc);
void func_arm9_020DF67C(void);
void func_arm9_020DF7EC(void);
void func_arm9_020DF7F8(void);
s32 func_arm9_020DF804(const void *data, s32 size, s32 tag);
void func_arm9_020DF810(void *dst, u32 size, void *done);
void func_arm9_020DF81C(WirelessState *state);
void func_arm9_020DF844(void);
void func_arm9_020DF874(u16 *src, u16 *dst, u32 n);
u16 *func_arm9_020DF8C8(u16 *src, u16 *dst, u32 n);
u16 func_arm9_020DF920(u16 unicode);
u16 func_arm9_020DF96C(u16 game);

/* ---- variables ---- */

/* The address "every console" for the search */
const u8 D_0211C094[6] = { 0xff, 0xff, 0xff, 0xff, 0xff, 0xff };

/* Letters of the game with their Unicode letters. 9632 = black square: letters without one */
const Letter D_0211C09C[193] = {
    { 0, 12288 }, { 1, 65296 }, { 2, 65297 }, { 3, 65298 },
    { 4, 65299 }, { 5, 65300 }, { 6, 65301 }, { 7, 65302 },
    { 8, 65303 }, { 9, 65304 }, { 10, 65305 }, { 11, 65295 },
    { 12, 65285 }, { 13, 65306 }, { 14, 8217 }, { 15, 8221 },
    { 16, 12539 }, { 17, 65292 }, { 18, 65294 }, { 19, 65281 },
    { 20, 65311 }, { 21, 65288 }, { 22, 65289 }, { 23, 65291 },
    { 24, 65293 }, { 25, 65309 }, { 26, 12540 }, { 27, 65374 },
    { 28, 8230 }, { 29, 12300 }, { 30, 12301 }, { 31, 177 },
    { 32, 65313 }, { 33, 65314 }, { 34, 65315 }, { 35, 65316 },
    { 36, 65317 }, { 37, 65318 }, { 38, 65319 }, { 39, 65320 },
    { 40, 65321 }, { 41, 65322 }, { 42, 65323 }, { 43, 65324 },
    { 44, 65325 }, { 45, 65326 }, { 46, 65327 }, { 47, 65328 },
    { 48, 65329 }, { 49, 65330 }, { 50, 65331 }, { 51, 65332 },
    { 52, 65333 }, { 53, 65334 }, { 54, 65335 }, { 55, 65336 },
    { 56, 65337 }, { 57, 65338 }, { 58, 65345 }, { 59, 65346 },
    { 60, 65347 }, { 61, 65348 }, { 62, 65349 }, { 63, 65350 },
    { 64, 65351 }, { 65, 65352 }, { 66, 65353 }, { 67, 65354 },
    { 68, 65355 }, { 69, 65356 }, { 70, 65357 }, { 71, 65358 },
    { 72, 65359 }, { 73, 65360 }, { 74, 65361 }, { 75, 65362 },
    { 76, 65363 }, { 77, 65364 }, { 78, 65365 }, { 79, 65366 },
    { 80, 65367 }, { 81, 65368 }, { 82, 65369 }, { 83, 65370 },
    { 84, 65290 }, { 85, 215 }, { 86, 8208 }, { 87, 8594 },
    { 88, 8592 }, { 89, 8593 }, { 90, 8595 }, { 91, 65286 },
    { 92, 65505 }, { 93, 9650 }, { 94, 23798 }, { 95, 9632 },
    { 96, 945 }, { 97, 946 }, { 98, 947 }, { 99, 949 },
    { 100, 948 }, { 101, 8734 }, { 102, 65312 }, { 103, 9834 },
    { 104, 9733 }, { 105, 65283 }, { 106, 65307 }, { 107, 65284 },
    { 108, 9632 }, { 109, 9632 }, { 110, 9632 }, { 111, 9632 },
    { 112, 9632 }, { 113, 9632 }, { 114, 9632 }, { 115, 9632 },
    { 116, 9632 }, { 117, 9632 }, { 118, 9632 }, { 119, 9632 },
    { 120, 32854 }, { 121, 38343 }, { 122, 28779 }, { 123, 29539 },
    { 124, 39080 }, { 125, 37489 }, { 126, 27700 }, { 127, 38647 },
    { 128, 9632 }, { 129, 9632 }, { 130, 9632 }, { 131, 9632 },
    { 132, 9632 }, { 133, 9632 }, { 134, 9632 }, { 135, 9632 },
    { 136, 9632 }, { 137, 9632 }, { 138, 9632 }, { 139, 9632 },
    { 140, 9632 }, { 141, 9632 }, { 142, 9632 }, { 143, 9632 },
    { 144, 9632 }, { 145, 9632 }, { 146, 9632 }, { 147, 9632 },
    { 148, 9632 }, { 149, 9632 }, { 150, 9632 }, { 151, 9632 },
    { 152, 9632 }, { 153, 9632 }, { 154, 9632 }, { 155, 9632 },
    { 156, 9632 }, { 157, 9632 }, { 158, 9632 }, { 159, 9632 },
    { 160, 9632 }, { 161, 9632 }, { 162, 9632 }, { 163, 9632 },
    { 164, 9632 }, { 165, 9632 }, { 166, 9632 }, { 167, 9632 },
    { 168, 9632 }, { 169, 9632 }, { 170, 9632 }, { 171, 9632 },
    { 172, 9632 }, { 173, 9632 }, { 174, 9632 }, { 175, 9632 },
    { 176, 9632 }, { 177, 9632 }, { 178, 9632 }, { 179, 9632 },
    { 180, 9632 }, { 181, 9632 }, { 182, 9632 }, { 183, 9632 },
    { 184, 9632 }, { 185, 9632 }, { 186, 9632 }, { 187, 9632 },
    { 188, 9632 }, { 189, 9632 }, { 190, 9632 }, { 191, 9632 },
    { 0xffff, 0xffff },
};

WirelessInterface D_0212F914 = {
    func_arm9_020DE6F0,
    func_arm9_020DEC1C,
    func_arm9_020DEC40,
    func_arm9_020DEC7C,
    func_arm9_020DEC94,
    func_arm9_020DEEDC,
    func_arm9_020DEFF4,
    func_arm9_020DF05C,
    func_arm9_020DF0DC,
    func_arm9_020DF14C,
    func_arm9_020DF1EC,
    func_arm9_020DF2F4,
    func_arm9_020DF324,
    func_arm9_020DF33C,
    0,
    0,
};

static LocalWork *D_021FA888;

/* Used where the ROM reads the pointer before the value that goes through it (020DE6F0, 020DEC94) */
static inline LocalWork *GetWork(void)
{
    return D_021FA888;
}

static inline BOOL IsChild(WirelessState *state)
{
    return state->isChild == 1;
}

/* 0x020DE564 */
const void *func_arm9_020DE564(void)
{
    return &D_0212F914;
}

/* 0x020DE570: the packet of console i. There is room for two; the third place that the test lets through runs into
 * received[] behind the buffer */
WirelessPacket *func_arm9_020DE570(s32 i)
{
    if (i < 0 || i > 2) {
        return 0;
    }
    return &D_021FA888->recv.packets[i];
}

/* 0x020DE5A4 */
WirelessPacket *func_arm9_020DE5A4(void)
{
    return &D_021FA888->send.packet;
}

/* 0x020DE5B8: aid of the only partner, 0xff = none or several */
u8 func_arm9_020DE5B8(void)
{
    u16 aids = sub_020db448() & 0xfffe;
    s32 i = 0;

    if (sub_0201926c(aids) != 1) {
        return 0xff;
    }
    for (; i < 16; i++) {
        if ((aids & (1 << i)) != 0) {
            return i;
        }
    }
    return 0;
}

/* 0x020DE610: callback for WM_SetIndCallback */
void func_arm9_020DE610(void)
{
}

/* 0x020DE614: callback for WM_SetGameInfo */
void func_arm9_020DE614(void)
{
}

/* 0x020DE618: the search has found a console */
void func_arm9_020DE618(BssDesc *desc)
{
    LocalInfo *info;
    LocalUnit *unit;
    s32 i;

    if (desc->gameInfoLength == 0) {
        return;
    }
    if (desc->userGameInfoLength != sizeof(LocalInfo)) {
        return;
    }
    info = &desc->info;
    if (info != 0) {
        if (info->count >= 1) {
            return;
        }
        if (info->key != D_021FA888->key) {
            return;
        }
    }
    unit = D_021FA888->units;
    for (i = 0; i < 4; i++, unit++) {
        if (unit != 0 && unit->desc.bssid[0] == desc->bssid[0] && unit->desc.bssid[1] == desc->bssid[1]
            && unit->desc.bssid[2] == desc->bssid[2] && unit->desc.bssid[3] == desc->bssid[3]
            && unit->desc.bssid[4] == desc->bssid[4] && unit->desc.bssid[5] == desc->bssid[5]) {
            func_arm9_020DF638(unit, desc);
            return;
        }
    }
    func_arm9_020DF5B4(desc);
}

/* 0x020DE6F0 */
void func_arm9_020DE6F0(WirelessState *state)
{
    s32 i;
    u16 channel;
    s32 count;
    LocalUnit *unit;

    if (state->step == 0) {
        return;
    }

    switch (sub_020db458()) {
    case 8:
    case 9:
    case 10:
        func_arm9_020DF7F8();
        func_arm9_020DF7EC();
        sub_020dbc10();
        state->step = 10;
        break;
    case 7:
        channel = sub_020db6c4();
        GetWork()->tgid = sub_02010cec();
        sub_020db918(4, D_021FA888->tgid, channel);
        break;
    }

    switch (state->step) {
    case 2:
        if (sub_020db458() == 1) {
            sub_020db47c();
            sub_02007528(&D_021FA888->recv, 0, sizeof(D_021FA888->recv));
            state->step = 3;
        }
        break;

    case 3:
        if (sub_020db458() == 5) {
            count = D_021FA888->own.count;
            GetWork()->own.count = sub_0201926c(sub_020db448()) - 1;
            if (GetWork()->own.count < count) {
                sub_02007528(&GetWork()->recv, 0, sizeof(GetWork()->recv));
            }
            GetWork()->own.ownAid = 0;
            GetWork()->own.partnerAid = func_arm9_020DE5B8();
            GetWork()->own.key = GetWork()->key;
            sub_02013354(func_arm9_020DE614, (const u16 *)&GetWork()->own, sizeof(LocalInfo), 0x400412, GetWork()->tgid, 1);
        }
        break;

    case 4:
        if (sub_020db458() == 1) {
            func_arm9_020DF518(-1);
            GetWork()->cur = -1;
            GetWork()->changed = 1;
            sub_020da94c(func_arm9_020DE618, D_0211C094, 0);
            state->step = 5;
        }
        break;

    case 5:
        GetWork()->own.ownAid = 0xff;
        GetWork()->own.partnerAid = 0xff;
        for (i = 0; i < 4; i++) {
            if (GetWork()->units[i].timer != 0) {
                GetWork()->units[i].timer--;
            }
        }
        for (i = 0; i < 4; i++) {
            if (GetWork()->units[i].timer - 1 == 0) {
                func_arm9_020DF518(i);
                i = 0;
                GetWork()->changed = 1;
            }
        }
        break;

    case 6:
        if (sub_020db458() == 2) {
            sub_020dace0();
        } else if (sub_020db458() == 1) {
            unit = &GetWork()->units[GetWork()->cur];
            sub_020db478(unit);
            sub_020dba2c(5, unit);
            state->step = 7;
        }
        break;

    case 7:
        if (sub_020db458() == 5) {
            GetWork()->own.ownAid = sub_020102ec();
            GetWork()->own.partnerAid = 0;
            if (func_arm9_020DE570(D_021FA888->own.partnerAid)->step == 8) {
                state->step = 8;
            }
        }
        break;

    case 11:
        if (sub_020db458() == 5) {
            sub_020dbc10();
        } else if (sub_020db458() == 2) {
            sub_020dace0();
        } else if (sub_020db458() == 1) {
            sub_020dbd54();
        } else if (sub_020db458() == 0) {
            if (D_021FA888 != 0) {
                sub_020dbe10(D_021FA888);
                D_021FA888 = 0;
            }
            sub_020dc478();
            state->step = 0;
        }
        break;

    case 8:
        if (func_arm9_020DE570(D_021FA888->own.partnerAid)->step == 9) {
            state->step = 9;
            break;
        }
        if (IsChild(state)) {
            if (sub_0201926c(sub_020db448()) - 1 == 0) {
                func_arm9_020DF7F8();
                func_arm9_020DF7EC();
                sub_020dbc10();
                state->step = 10;
            }
        }
        if (sub_020dc81c() > 0) {
            func_arm9_020DF7F8();
            func_arm9_020DF7EC();
            sub_020dbc10();
            state->step = 10;
        }
        break;

    case 9:
        if (IsChild(state)) {
            if (sub_0201926c(sub_020db448()) - 1 == 0) {
                sub_020dbc10();
                state->step = 11;
            }
        } else if (func_arm9_020DE570(D_021FA888->own.partnerAid)->step == 9) {
            sub_020dbc10();
            state->step = 11;
        }
        break;
    }
}

/* 0x020DEC1C */
void func_arm9_020DEC1C(WirelessState *state)
{
    if (state->step == 0) {
        return;
    }
    func_arm9_020DF35C();
    func_arm9_020DF4E8(state);
}

/* 0x020DEC40 */
s32 func_arm9_020DEC40(WirelessState *state, void *text, s32 length)
{
    if (state->step != 0 && state->step != 1) {
        return 0;
    }
    sub_020dd0f8(&D_021FA828, &D_021FA888->own.name);
    return 1;
}

/* 0x020DEC7C */
s32 func_arm9_020DEC7C(WirelessState *state, void *name)
{
    sub_020dd0f8(&D_021FA828, name);
    return 1;
}

/* 0x020DEC94 */
s32 func_arm9_020DEC94(WirelessState *state, s32 command, s32 value)
{
    s32 ret = 1;

    switch (command) {
    case 1:
        if (state->step != 0) {
            ret = 0;
            break;
        }
        sub_020dc448(state->id);
        D_021FA888 = sub_020dbda0(sizeof(LocalWork), 0x20);
        func_arm9_020DF67C();
        D_021FA888->own.id = state->id;
        sub_020db800();
        sub_02011498(func_arm9_020DE610);
        sub_020db438(0x400412);
        func_arm9_020DF518(-1);
        GetWork()->cur = -1;
        sub_02007528(&D_021FA888->send, 0, sizeof(D_021FA888->send));
        sub_02007528(&D_021FA888->recv, 0, sizeof(D_021FA888->recv));
        D_021FA888->key = state->key;
        state->isChild = 0;
        state->unk0_2 = 1;
        func_arm9_020DF0DC(0, D_021FA838, D_021FA820.infoSize);
        state->step = 1;
        break;
    case 2:
        state->isChild = 1;
        state->step = 2;
        break;
    case 3:
        state->isChild = 0;
        state->step = 4;
        break;
    case 4:
        if (sub_020db458() == 0) {
            state->step = 0;
            break;
        }
        if (sub_020db458() == 5) {
            if (state->step == 9) {
                break;
            }
            if (state->step == 8) {
                state->step = 9;
                break;
            }
        }
        state->step = 11;
        break;
    case 5:
        if (IsChild(state)) {
            if (sub_0201926c(sub_020db448()) - 1 == 0) {
                func_arm9_020DF7F8();
                func_arm9_020DF7EC();
                sub_020dbc10();
                state->step = 10;
            } else {
                if (func_arm9_020DE570(D_021FA888->own.partnerAid)->step != 7) {
                    ret = 0;
                } else {
                    state->step = 8;
                }
            }
        } else {
            if (state->step == 5) {
                if (D_021FA888->units[value].timer == 0) {
                    ret = 0;
                } else {
                    D_021FA888->cur = value;
                    state->step = 6;
                }
            }
        }
        break;
    }
    return ret;
}

/* 0x020DEEDC */
s32 func_arm9_020DEEDC(WirelessState *state, s32 what)
{
    s32 r = 0;

    switch (what) {
    case 0:
        if (state->step == 0) {
            r = 1;
        }
        break;
    case 1:
        if (state->isChild == 1) {
            r = 1;
        }
        break;
    case 2:
        if (state->isChild == 1) {
            r = 1;
        }
        if (r != 0) {
            r = 0;
        } else {
            r = D_021FA888->changed;
            D_021FA888->changed = 0;
        }
        break;
    case 3:
        if (sub_020db458() == 1) {
            r = 1;
        }
        break;
    case 4:
        if (state->step == 10) {
            r = 1;
        }
        break;
    case 5:
        if (state->step == 8) {
            r = 1;
        }
        break;
    case 6:
        if (D_021FA888->own.partnerAid != 0xff) {
            if (func_arm9_020DE570(D_021FA888->own.partnerAid)->ready == 1) {
                r = 1;
            }
        }
        break;
    case 12:
        if (state->step != 8) {
            r = 1;
        }
        break;
    }
    return r;
}

/* 0x020DEFF4 */
s32 func_arm9_020DEFF4(WirelessState *state)
{
    s32 r = 5;

    if (state->step != 10) {
        return 0;
    }
    switch (sub_020db468()) {
    case 12:
        r = 1;
        break;
    case 20:
        r = 2;
        break;
    case 21:
        r = 3;
        break;
    case 23:
        r = 1;
        break;
    }
    return r;
}

/* 0x020DF05C */
s32 func_arm9_020DF05C(WirelessState *state)
{
    u32 ok = (D_021FA888 != 0);

    if (!ok) {
        return 0;
    }
    if (state->step != 8) {
        return 0;
    }
    switch (sub_02011018()) {
    case 0:
        return 0;
    case 1:
        return 1;
    case 2:
        return 2;
    case 3:
        return 3;
    default:
        return 0;
    }
}

/* 0x020DF0DC */
void func_arm9_020DF0DC(WirelessState *state, const void *src, s32 size)
{
    u32 ok = (D_021FA888 != 0);

    if (!ok) {
        return;
    }
    if (size < 0) {
        return;
    }
    if (size > 0x40) {
        return;
    }
    sub_02007528(D_021FA888->own.info, 0, 0x40);
    if (size <= 0) {
        return;
    }
    sub_020075bc(src, D_021FA888->own.info, size);
}

/* 0x020DF14C */
s32 func_arm9_020DF14C(WirelessState *state)
{
    s32 n;
    s32 i;
    u32 ok;

    n = 0;
    ok = (D_021FA888 != 0);
    if (!ok) {
        return 0;
    }
    if (IsChild(state)) {
        if (D_021FA888->own.ownAid == 0xff) {
            return 0;
        }
        n = D_021FA888->own.count;
    } else {
        for (i = 0; i < 4; i++) {
            if (D_021FA888->units[i].timer != 0) {
                n++;
            }
        }
    }
    return n;
}

/* 0x020DF1EC */
u32 func_arm9_020DF1EC(WirelessState *state, s32 i, void *out)
{
    WirelessEntry *entry = out;
    u32 ok = (D_021FA888 != 0);

    if (!ok) {
        return FALSE;
    }
    D_021FA888->changed = 0;
    if (IsChild(state)) {
        WirelessPacket *packet;
        u8 aid = D_021FA888->own.partnerAid;
        BOOL result = FALSE;

        if (aid == 0xff) {
            return result;
        }
        packet = func_arm9_020DE570(aid);
        if (entry != 0) {
            sub_020dd0f8(&packet->name, &entry->name);
            sub_02007528(entry->info, 0, 0x40);
        }
        return TRUE;
    } else {
        LocalInfo *info;
        BOOL result = FALSE;

        if (D_021FA888->units[i].timer == 0) {
            return result;
        }
        info = &D_021FA888->units[i].desc.info;
        if (info != 0) {
            if (entry != 0) {
                sub_020dd0f8(&info->name, &entry->name);
                sub_020075bc(info->info, entry->info, 0x40);
            }
            return TRUE;
        }
        return TRUE;
    }
}

/* 0x020DF2F4 */
void func_arm9_020DF2F4(WirelessState *state, void *done)
{
    void *buffer = sub_020dd25c(state);
    s32 size = sub_020dd264(state);

    func_arm9_020DF810(buffer, size, done);
}

/* 0x020DF324 */
s32 func_arm9_020DF324(WirelessState *state, const void *data, s32 size, s32 tag)
{
    return func_arm9_020DF804(data, size, tag);
}

/* 0x020DF33C */
u32 func_arm9_020DF33C(WirelessState *state)
{
    return func_arm9_020DE5A4()->tag != -1;
}

/* 0x020DF35C: hands the own packet over and fetches the others */
void func_arm9_020DF35C(void)
{
    u16 *data;
    u16 i;
    WirelessPacket *packet;

    if (sub_020db458() == 5) {
        if (sub_020dbb4c(func_arm9_020DE5A4()) != 0) {
            for (i = 0; i < 2; i++) {
                data = 0;
                if ((sub_020db448() & (1 << i)) != 0) {
                    data = sub_020dbb2c(i);
                }
                packet = func_arm9_020DE570(i);
                if (data != 0) {
                    sub_020075bc(data, packet, sizeof(WirelessPacket));
                    D_021FA888->received[i] = 1;
                } else {
                    D_021FA888->received[i] = 0;
                    if (packet != 0) {
                        packet->tag = -1;
                    }
                }
            }
            for (; i < 16; i++) {
                packet = func_arm9_020DE570(i);
                if (packet != 0) {
                    packet->tag = -1;
                }
                D_021FA888->received[i] = 0;
            }
            D_021FA888->notSent = 0;
            func_arm9_020DF844();
        } else {
            for (i = 0; i < 16; i++) {
                D_021FA888->received[i] = 0;
            }
            D_021FA888->notSent = 1;
        }
    } else {
        for (i = 0; i < 16; i++) {
            D_021FA888->received[i] = 0;
        }
        D_021FA888->notSent = 0;
    }
}

/* 0x020DF4E8 */
void func_arm9_020DF4E8(WirelessState *state)
{
    func_arm9_020DE5A4();
    if (D_021FA888->notSent != 0) {
        return;
    }
    func_arm9_020DF81C(state);
}

/* 0x020DF518: takes unit i out of the list, -1 = all */
void func_arm9_020DF518(s32 i)
{
    if (i < 0) {
        sub_02007528(D_021FA888->units, 0, sizeof(D_021FA888->units));
        return;
    }
    if (i >= 4) {
        return;
    }
    while (i < 3) {
        sub_020075bc(&D_021FA888->units[i + 1], &D_021FA888->units[i], sizeof(LocalUnit));
        i++;
    }
    sub_02007528(&D_021FA888->units[i], 0, sizeof(LocalUnit));
}

/* 0x020DF5B4: puts a console into the first free place */
s32 func_arm9_020DF5B4(BssDesc *desc)
{
    s32 i;
    LocalUnit *unit;

    if (desc == 0) {
        return 0;
    }
    unit = D_021FA888->units;
    for (i = 0; i < 4; i++, unit++) {
        if (unit != 0 && unit->timer == 0) {
            unit->desc = *desc;
            unit->timer = 0xf0;
            D_021FA888->changed = 1;
            return 1;
        }
    }
    return 0;
}

/* 0x020DF638 */
void func_arm9_020DF638(LocalUnit *unit, BssDesc *desc)
{
    unit->desc = *desc;
    unit->timer = 0xf0;
    D_021FA888->changed = 1;
}

/* 0x020DF67C */
void func_arm9_020DF67C(void)
{
    OwnerInfo info;
    LocalWork *o;
    WirelessPacket *packet;
    s32 i;

    o = D_021FA888;
    o->tgid = sub_02010cec();
    sub_02007528(&o->own, 0, sizeof(o->own));
    if (D_021FA828.length == 0) {
        sub_02006d84(&info);
        sub_02007528(&D_021FA828, 0, sizeof(D_021FA828));
        D_021FA828.length = info.nameLength;
        if (D_021FA828.length > 7) {
            D_021FA828.length = 7;
        }
        sub_020075bc(info.name, D_021FA828.text, D_021FA828.length << 1);
    }
    sub_020dd0f8(&D_021FA828, &D_021FA888->own.name);
    if (D_021FA820.infoSize == 0) {
        sub_02007528(D_021FA838, 0, sizeof(D_021FA838));
    }
    func_arm9_020DF0DC(0, D_021FA838, D_021FA820.infoSize);
    o->own.ownAid = 0xff;
    o->own.partnerAid = 0xff;
    func_arm9_020DF518(-1);
    o->changed = 1;
    o->cur = -1;
    sub_02007528(&o->send, 0, sizeof(o->send));
    sub_02007528(&o->recv, 0, sizeof(o->recv));
    for (i = 0; i < 16; i++) {
        packet = func_arm9_020DE570(i);
        if (packet != 0) {
            packet->tag = -1;
        }
        o->received[i] = 0;
    }
    o->notSent = 0;
    func_arm9_020DF7EC();
    func_arm9_020DF7F8();
}

/* 0x020DF7EC */
void func_arm9_020DF7EC(void)
{
    sub_020dc4a4();
}

/* 0x020DF7F8 */
void func_arm9_020DF7F8(void)
{
    sub_020dc4ec();
}

/* 0x020DF804 */
s32 func_arm9_020DF804(const void *data, s32 size, s32 tag)
{
    return sub_020dc528(data, size, tag);
}

/* 0x020DF810 */
void func_arm9_020DF810(void *dst, u32 size, void *done)
{
    sub_020dc5a4(dst, size, done);
}

/* 0x020DF81C */
void func_arm9_020DF81C(WirelessState *state)
{
    WirelessPacket *packet = func_arm9_020DE5A4();

    sub_020dc5d0(packet, state->step, &D_021FA888->own.name);
}

/* 0x020DF844 */
void func_arm9_020DF844(void)
{
    LocalWork *o = D_021FA888;

    if (o->own.ownAid != 0xff && o->own.partnerAid != 0xff) {
        sub_020dc72c(func_arm9_020DE570(o->own.partnerAid));
    }
}

/* 0x020DF874 */
void func_arm9_020DF874(u16 *src, u16 *dst, u32 n)
{
    u16 j = 0;
    u16 i;

    for (i = 0; i < n; i++) {
        dst[j] = func_arm9_020DF96C(src[i]);
        j++;
    }
}

/* 0x020DF8C8 */
u16 *func_arm9_020DF8C8(u16 *src, u16 *dst, u32 n)
{
    u16 j = 0;
    u16 i;

    for (i = 0; i < n; i++) {
        dst[j] = func_arm9_020DF920(src[i]);
        j++;
    }
    return dst + j;
}

/* 0x020DF920 */
u16 func_arm9_020DF920(u16 unicode)
{
    s32 i = 0;

    do {
        if (unicode == D_0211C09C[i].unicode) {
            return D_0211C09C[i].game;
        }
        i++;
    } while (D_0211C09C[i].unicode != 0xffff);
    return 0x10;
}

/* 0x020DF96C */
u16 func_arm9_020DF96C(u16 game)
{
    s32 i = 0;

    do {
        if (game == D_0211C09C[i].game) {
            return D_0211C09C[i].unicode;
        }
        i++;
    } while (D_0211C09C[i].game != 0xffff);
    return 0x30fb;
}
