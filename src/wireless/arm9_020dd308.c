/* Merged source file: arm9 0x020DD308-0x020DE564, 36 functions, with the file's own data.
 * The session over the Nintendo Wi-Fi Connection (library DWC): connecting, login, friend list, matching two players and the
 * packets between them. 020DD364 hands out the table of its functions.
 *   .data 0x0212F844-0x0212F914, .bss 0x021FA884-0x021FA888
 * Compiler 2.0/sp1p5; check with -str noreuse (the same string stands several times).
 * The end at 020DE564 comes from the data: the next table 0212F914 stands behind the strings of this file. */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_e.h"
#include "shared/arm9_lib_h.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_game_i.h"
#include "shared/overlays_h.h"
#include "shared/globals_h.h"
#include "shared/structs_h.h"

/* A buffer for one packet, larger than the packet */
typedef union PacketBuffer {
    WirelessPacket packet;
    u8 bytes[0x200];
} PacketBuffer;

/* Work object of this kind of session */
typedef struct WifiWork {
    s32 initResult;         /* result of DWC_Init: 3 = the test 7 is true */
    u16 connected : 1;      /* 0x04 */
    u16 loggedIn : 1;
    u16 listReady : 1;      /* the friend list on the server is up to date */
    u16 matched : 2;        /* 1 = partner found, 2 = failed */
    u16 closed : 1;         /* the partner is gone */
    u16 sending : 1;
    u16 received : 1;
    u16 partnerOk : 1;      /* last answer of the partner: "OK" or "NG" */
    u16 unk4_9 : 7;
    u8 unk6[0x1a];
    PacketBuffer send;      /* 0x0020 */
    PacketBuffer recv;      /* 0x0220 */
    FriendName name;        /* 0x0420 */
    u8 inet[0xc];           /* 0x0430: DWCInetControl */
    u8 match[0xdec];        /* 0x043c: DWCFriendsMatchControl */
    FriendRoster *roster;   /* 0x1228 */
    s32 error;              /* 0x122c */
    s32 errorType;          /* 0x1230 */
    s32 pings;              /* 0x1234: sent without an answer */
    u8 ownAid;              /* 0x1238: 0xff = none */
    u8 partnerAid;          /* 0x1239 */
    u8 unk123A[2];
} WifiWork;                 /* 0x123c */

/* ---- functions of this file ---- */

void *func_arm9_020DD308(s32 name, u32 size, s32 align);
void func_arm9_020DD33C(s32 name, void *block, u32 size);
const void *func_arm9_020DD364(void);
void func_arm9_020DD370(WirelessState *state);
s32 func_arm9_020DD630(WirelessState *state, void *text, s32 length);
s32 func_arm9_020DD684(WirelessState *state, void *name);
s32 func_arm9_020DD69C(WirelessState *state, s32 command, s32 value);
s32 func_arm9_020DDA24(WirelessState *state, s32 what);
s32 func_arm9_020DDB94(WirelessState *state);
void func_arm9_020DDC04(WirelessState *state, void *done);
s32 func_arm9_020DDC60(WirelessState *state, const void *data, s32 size, s32 tag);
u32 func_arm9_020DDC78(WirelessState *state);
s32 func_arm9_020DDCDC(WirelessState *state, void *roster);
u32 func_arm9_020DDD0C(WirelessState *state);
void func_arm9_020DDD3C(void);
void func_arm9_020DDE88(void);
s32 func_arm9_020DDEC0(void);
void func_arm9_020DDEF8(void);
void func_arm9_020DDF1C(void);
s32 func_arm9_020DDF28(const void *data, s32 size, s32 tag);
void func_arm9_020DDF34(void *dst, u32 size, void *done);
void func_arm9_020DDF40(WirelessState *state);
void func_arm9_020DDFD8(void);
void func_arm9_020DDFF4(void);
void func_arm9_020DE010(u8 aid);
void func_arm9_020DE074(void);
void func_arm9_020DE090(void);
void func_arm9_020DE130(s32 error, s32 isLocal, s32 isServer, s32 aid);
void func_arm9_020DE184(s32 i, s32 status, const char *text, void *param);
void func_arm9_020DE284(s32 i, s32 status, const char *text, void *param);
void func_arm9_020DE2FC(void);
void func_arm9_020DE31C(void);
void func_arm9_020DE33C(s32 error, s32 changed);
void func_arm9_020DE37C(s32 error);
void func_arm9_020DE3E0(s32 error, s32 cancel);
s32 func_arm9_020DE4D4(s32 i, void *param);

/* ---- variables ---- */

u8 D_0212F848[] = "OK";
u8 D_0212F844[] = "NG";

WirelessInterface D_0212F84C = {
    func_arm9_020DD370,
    0,
    func_arm9_020DD630,
    func_arm9_020DD684,
    func_arm9_020DD69C,
    func_arm9_020DDA24,
    0,
    func_arm9_020DDB94,
    0,
    0,
    0,
    func_arm9_020DDC04,
    func_arm9_020DDC60,
    func_arm9_020DDC78,
    func_arm9_020DDCDC,
    func_arm9_020DDD0C,
};

static WifiWork *D_021FA884;

/* 0x020DD308: DWCAllocEx */
void *func_arm9_020DD308(s32 name, u32 size, s32 align)
{
    s32 v;
    void *r;

    v = sub_02006b84();
    r = sub_020dbda0(size, align);
    sub_02006b98(v);
    return r;
}

/* 0x020DD33C: DWCFreeEx */
void func_arm9_020DD33C(s32 name, void *block, u32 size)
{
    s32 v;

    if (block == 0) {
        return;
    }
    v = sub_02006b84();
    sub_020dbe10(block);
    sub_02006b98(v);
}

/* 0x020DD364 */
const void *func_arm9_020DD364(void)
{
    return &D_0212F84C;
}

/* 0x020DD370 */
void func_arm9_020DD370(WirelessState *state)
{
    WifiWork *o;
    FriendRoster *roster;
    u32 n;
    u16 name[0x1a];

    switch (state->step) {
    case 0xb:
        o = D_021FA884;
        if (o->matched != 0) {
            sub_0209d178();
            D_021FA884->matched = 0;
        } else if (o->loggedIn != 0) {
            sub_0209d8e8();
            D_021FA884->loggedIn = 0;
        } else if (o->connected != 0) {
            if (sub_0209bbc8() != 0) {
                D_021FA884->connected = 0;
            }
        } else {
            if (o != 0) {
                sub_020dbe10(o);
                D_021FA884 = 0;
            }
            sub_020dc478();
            state->step = 0;
        }
        break;
    case 0xd:
        sub_0209bd70();
        if (sub_0209be04() != 0) {
            if (sub_0209b9bc(0) == 0) {
                o = D_021FA884;
                o->connected = 1;
                sub_02096a8c(o->roster);
                roster = o->roster;
                sub_0209da5c(o->match, roster, 0x2b63, "Digidwndskds", "SEmI1f", 0, 0, roster->friends, 0x10);
                sub_02007528(name, 0, sizeof(name));
                n = D_021FA884->name.length;
                if (n > 0x19) {
                    n = 0x19;
                }
                sub_020075bc(D_021FA884->name.text, name, n * 2);
                sub_0209d54c(name, 0, func_arm9_020DE37C, 0);
                state->step = 0xe;
            }
        }
        break;
    case 0xe:
        sub_0209d65c();
        if (D_021FA884->loggedIn != 0) {
            D_021FA884->loggedIn = 1;
            sub_02096d20(D_021FA884->roster);
            state->step = 0xf;
        }
        break;
    case 0xf:
        sub_0209d65c();
        break;
    case 0x10:
        sub_0209d65c();
        n = D_021FA884->matched;
        if (n != 0) {
            if (n == 1) {
                state->step = 0x11;
            } else if (n == 2) {
                state->step = 0xf;
            }
        }
        break;
    case 0x11:
        sub_0209d65c();
        func_arm9_020DDF40(state);
        func_arm9_020DDFD8();
        if (sub_020dc81c() > 0) {
            state->step = 0xa;
        }
        break;
    }
    if (D_021FA884 != 0) {
        if (sub_0209b8cc(&D_021FA884->error, &D_021FA884->errorType) != 0) {
            state->step = 0xa;
        }
    }
}

/* 0x020DD630 */
s32 func_arm9_020DD630(WirelessState *state, void *text, s32 length)
{
    WifiWork *o = D_021FA884;
    u32 ok = (o != 0);
    u8 step;

    if (!ok) {
        return 0;
    }
    step = state->step;
    if (step != 0 && step != 0xc) {
        return 0;
    }
    sub_020dd0f8(&D_021FA828, &o->name);
    return 1;
}

/* 0x020DD684 */
s32 func_arm9_020DD684(WirelessState *state, void *name)
{
    sub_020dd0f8(&D_021FA828, name);
    return 1;
}

/* 0x020DD69C */
s32 func_arm9_020DD69C(WirelessState *state, s32 command, s32 value)
{
    s32 ret;
    WifiWork *o;

    ret = 1;
    if (state->step == 10 && D_021FA884->error != 0) {
        D_021FA884->error = 0;
        sub_0209b8a4();
    }
    switch (command) {
    case 6:
        if (state->step != 0) {
            ret = 0;
        } else {
            func_arm9_020DDE88();
        }
        break;
    case 1:
        if (state->step != 0) {
            ret = 0;
        } else {
            sub_020dc448(state->id);
            D_021FA884 = sub_020dbda0(sizeof(WifiWork), 0x20);
            func_arm9_020DDD3C();
            sub_0209bb1c(func_arm9_020DD308, func_arm9_020DD33C);
            D_021FA884->connected = 0;
            D_021FA884->loggedIn = 0;
            D_021FA884->matched = 0;
            D_021FA884->closed = 0;
            D_021FA884->sending = 0;
            D_021FA884->received = 0;
            D_021FA884->partnerOk = 0;
            D_021FA884->pings = 0;
            D_021FA884->error = 0;
            sub_0209b8a4();
            o = D_021FA884;
            o->initResult = func_arm9_020DDEC0();
            state->step = 0xc;
        }
        break;
    case 4:
        state->step = 0xb;
        break;
    case 7:
        o = D_021FA884;
        if (o->connected != 0) {
            ret = 0;
        } else {
            sub_0209bf68(o->inet);
            sub_0209bf04(2);
            sub_0209be54();
            state->step = 0xd;
        }
        break;
    case 9:
        if (state->step != 0xf) {
            ret = 0;
        } else {
            o = D_021FA884;
            if (o->listReady == 0) {
                ret = 0;
            } else {
                o->matched = 0;
                sub_020a7eac(0, "game_mtype", "anybodyfilterUSA");
                sub_020a7fe8(0, "gmode", &state->key);
                sub_020a7fe8(0, "grade", &state->key2);
                sub_0209d404(2, "game_mtype = 'anybodyfilterUSA'", func_arm9_020DE3E0, 0, func_arm9_020DE4D4, state);
                state->step = 0x10;
            }
        }
        break;
    case 10:
        if (state->step != 0xf) {
            ret = 0;
        } else {
            o = D_021FA884;
            if (o->listReady == 0) {
                ret = 0;
            } else {
                o->matched = 0;
                sub_020a7fe8(0, "gmode", &state->key);
                sub_020a7fe8(0, "grade", &state->key2);
                sub_0209d258(0, 0, 2, 0, func_arm9_020DE3E0, 0, func_arm9_020DE4D4, state);
                state->step = 0x10;
            }
        }
        break;
    case 11:
        if (sub_020a8120() == 0) {
            ret = 0;
        } else {
            sub_020a817c();
        }
        break;
    case 8:
        o = D_021FA884;
        o->listReady = 0;
        sub_0209d4a4(0, func_arm9_020DE33C, 0, func_arm9_020DE284, 0, func_arm9_020DE2FC, 0);
        sub_0209fb3c(func_arm9_020DE31C, 0);
        break;
    }
    return ret;
}

/* 0x020DDA24 */
s32 func_arm9_020DDA24(WirelessState *state, s32 what)
{
    s32 r;
    u8 own;
    u8 partner;

    r = 0;
    switch (what) {
    case 0:
        if (state->step == 0) {
            r = 1;
        }
        break;
    case 7:
        if (D_021FA884->initResult == 3) {
            r = 1;
        }
        break;
    case 8:
        if (state->step == 0xf) {
            r = 1;
        }
        break;
    case 4:
        if (state->step == 0xa) {
            r = 1;
        }
        break;
    case 10:
        r = sub_0209bfe0() != 1;
        break;
    case 5:
        if (state->step == 0x11) {
            r = 1;
        }
        break;
    case 12:
        if (D_021FA884->closed == 1) {
            r = 1;
        }
        break;
    case 11:
        if (D_021FA884->pings > 1) {
            r = 1;
        }
        break;
    case 9:
        if (state->step == 0xf) {
            if (D_021FA884->listReady != 0) {
                r = 1;
            }
        }
        break;
    case 6:
        if (D_021FA884->partnerOk == 1) {
            return 1;
        }
        break;
    case 1:
        own = D_021FA884->ownAid;
        if (own != 0xff) {
            partner = D_021FA884->partnerAid;
            if (partner != 0xff) {
                if (own < partner) {
                    r = 1;
                }
            }
        }
        break;
    }
    return r;
}

/* 0x020DDB94 */
s32 func_arm9_020DDB94(WirelessState *state)
{
    u32 ok = (D_021FA884 != 0);

    if (!ok) {
        return 0;
    }
    switch (sub_0209bb90()) {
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

/* 0x020DDC04 */
void func_arm9_020DDC04(WirelessState *state, void *done)
{
    void *buffer = sub_020dd25c(state);
    s32 size = sub_020dd264(state);

    func_arm9_020DDF34(buffer, size, done);
    if (done != 0) {
        sub_020dc334(D_0212F848, 2, 0x80000000);
    } else {
        sub_020dc334(D_0212F844, 2, 0x80000000);
    }
}

/* 0x020DDC60 */
s32 func_arm9_020DDC60(WirelessState *state, const void *data, s32 size, s32 tag)
{
    return func_arm9_020DDF28(data, size, tag);
}

/* 0x020DDC78 */
u32 func_arm9_020DDC78(WirelessState *state)
{
    WifiWork *o = D_021FA884;

    if (o->partnerAid == 0xff) {
        return 1;
    }
    if (o->sending == 1) {
        return 1;
    }
    if (sub_020a8dbc(o->partnerAid) == 0) {
        return 1;
    }
    return o->send.packet.tag != -1;
}

/* 0x020DDCDC */
s32 func_arm9_020DDCDC(WirelessState *state, void *roster)
{
    WifiWork *o = D_021FA884;
    u32 ok = (o != 0);

    if (!ok) {
        return 0;
    }
    o->roster = roster;
    return 1;
}

/* 0x020DDD0C. One expression, not two returns: the ROM predicates both arms (moveq; addne, ldrne, rsbne) */
u32 func_arm9_020DDD0C(WirelessState *state)
{
    WifiWork *o = D_021FA884;
    u32 ok = (o != 0);

    return !ok ? 0 : -o->error;
}

/* 0x020DDD3C */
void func_arm9_020DDD3C(void)
{
    WifiWork *o;
    OwnerInfo info;

    o = D_021FA884;
    o->initResult = 0;
    o->connected = 0;
    o->loggedIn = 0;
    o->listReady = 0;
    o->matched = 0;
    o->closed = 0;
    o->sending = 0;
    o->received = 0;
    o->unk4_9 = 0;
    sub_02007528(&o->send, 0, sizeof(o->send));
    sub_02007528(&o->recv, 0, sizeof(o->recv));
    sub_02007528(&o->name, 0, sizeof(o->name));
    if (D_021FA828.length == 0) {
        sub_02006d84(&info);
        sub_02007528(&D_021FA828, 0, sizeof(D_021FA828));
        D_021FA828.length = info.nameLength;
        if (D_021FA828.length > 7) {
            D_021FA828.length = 7;
        }
        sub_020075bc(info.name, D_021FA828.text, D_021FA828.length << 1);
    }
    sub_020dd0f8(&D_021FA828, &o->name);
    o->roster = 0;
    o->error = 0;
    o->errorType = 0;
    o->pings = 0;
    o->ownAid = 0xff;
    o->partnerAid = 0xff;
    func_arm9_020DDEF8();
    func_arm9_020DDF1C();
}

/* 0x020DDE88 */
void func_arm9_020DDE88(void)
{
    void *work;

    sub_0209bc44();
    sub_0209bf04(2);
    work = sub_020dbda0(0x40000, 0x20);
    func_ov03_02233FD8(work, 1, 0x20);
    sub_020dbe10(work);
}

/* 0x020DDEC0 */
s32 func_arm9_020DDEC0(void)
{
    void *work;
    s32 r;

    sub_0209bc44();
    sub_0209bf04(2);
    work = sub_020dbda0(0x700, 0x20);
    r = sub_02096a28(work);
    sub_020dbe10(work);
    return r;
}

/* 0x020DDEF8 */
void func_arm9_020DDEF8(void)
{
    sub_020dc4a4();
    D_021FA884->sending = 0;
}

/* 0x020DDF1C */
void func_arm9_020DDF1C(void)
{
    sub_020dc4ec();
}

/* 0x020DDF28 */
s32 func_arm9_020DDF28(const void *data, s32 size, s32 tag)
{
    return sub_020dc528(data, size, tag);
}

/* 0x020DDF34 */
void func_arm9_020DDF34(void *dst, u32 size, void *done)
{
    sub_020dc5a4(dst, size, done);
}

/* 0x020DDF40 */
void func_arm9_020DDF40(WirelessState *state)
{
    WifiWork *o = D_021FA884;

    if (o->partnerAid == 0xff) {
        return;
    }
    if (sub_020a8dbc(o->partnerAid) == 0) {
        return;
    }
    if (D_021FA884->sending == 1 || D_021FA884->received == 1) {
        return;
    }
    if (sub_020dc5d0(&o->send.packet, state->step, &D_021FA884->name) != 1) {
        return;
    }
    sub_020a8b6c(1 << D_021FA884->partnerAid, &o->send.packet, sizeof(WirelessPacket));
}

/* 0x020DDFD8 */
void func_arm9_020DDFD8(void)
{
    D_021FA884->received = 0;
}

/* 0x020DDFF4: DWCUserPingCallback */
void func_arm9_020DDFF4(void)
{
    D_021FA884->pings = 0;
}

/* 0x020DE010: DWCUserRecvTimeoutCallback */
void func_arm9_020DE010(u8 aid)
{
    if (D_021FA884->closed == 1) {
        return;
    }
    D_021FA884->pings++;
    if (D_021FA884->pings <= 1) {
        if (sub_020a8aa4(aid) != 0) {
            return;
        }
    }
    sub_0209d10c(aid);
}

/* 0x020DE074: DWCUserSendCallback */
void func_arm9_020DE074(void)
{
    D_021FA884->sending = 0;
}

/* 0x020DE090: DWCUserRecvCallback */
void func_arm9_020DE090(void)
{
    WifiWork *o = D_021FA884;

    if (o->recv.packet.tag == 0x80000000) {
        if (o->recv.packet.data[0] == D_0212F848[0] && o->recv.packet.data[1] == D_0212F848[1]) {
            o->partnerOk = 1;
            return;
        }
        if (o->recv.packet.data[0] == D_0212F844[0] && o->recv.packet.data[1] == D_0212F844[1]) {
            o->partnerOk = 0;
            return;
        }
    }
    sub_020dc72c(&o->recv.packet);
    D_021FA884->received = 1;
}

/* 0x020DE130: DWCConnectionClosedCallback */
void func_arm9_020DE130(s32 error, s32 isLocal, s32 isServer, s32 aid)
{
    WifiWork *o = D_021FA884;

    if (aid != o->ownAid) {
        if (aid == o->partnerAid) {
            o->closed = 1;
        }
    }
    D_021FA884->ownAid = 0xff;
    D_021FA884->partnerAid = 0xff;
}

/* 0x020DE184: takes the name out of the status text of friend i */
void func_arm9_020DE184(s32 i, s32 status, const char *text, void *param)
{
    FriendName name;

    if (sub_0209fb30(text, sub_0201db5c(text), (char *)&name, sizeof(name)) != sizeof(name)) {
        return;
    }
    if (sub_020dd108(name, D_021FA884->roster->names[i]) == 0) {
        sub_020dd0f8(&name, &D_021FA884->roster->names[i]);
        D_021FA884->roster->changed = 1;
    }
}

/* 0x020DE284: DWCFriendStatusCallback. status 0 and 1 = the friend is offline */
void func_arm9_020DE284(s32 i, s32 status, const char *text, void *param)
{
    s32 online;

    switch (status) {
    case 1:
        online = 0;
        break;
    case 0:
        online = 0;
        break;
    case 2:
        online = 1;
        break;
    case 3:
        online = 1;
        break;
    case 4:
        online = 1;
        break;
    case 5:
        online = 1;
        break;
    case 6:
        online = 1;
        break;
    default:
        online = 0;
        break;
    }
    if (online != 0) {
        func_arm9_020DE184(i, status, text, param);
    }
}

/* 0x020DE2FC: DWCDeleteFriendListCallback */
void func_arm9_020DE2FC(void)
{
    D_021FA884->roster->changed = 1;
}

/* 0x020DE31C: DWCBuddyFriendCallback */
void func_arm9_020DE31C(void)
{
    D_021FA884->roster->changed = 1;
}

/* 0x020DE33C: DWCUpdateServersCallback */
void func_arm9_020DE33C(s32 error, s32 changed)
{
    if (error != 0) {
        return;
    }
    D_021FA884->listReady = 1;
    if (changed == 0) {
        return;
    }
    D_021FA884->roster->changed = 1;
}

/* 0x020DE37C: DWCLoginCallback */
void func_arm9_020DE37C(s32 error)
{
    if (error != 0) {
        return;
    }
    sub_0209fc04((const char *)&D_021FA884->name, sizeof(FriendName));
    sub_0209d230(func_arm9_020DE130, 0);
    sub_020a8a84(func_arm9_020DE074);
    sub_020a8a64(func_arm9_020DE090);
    D_021FA884->loggedIn = 1;
}

/* 0x020DE3E0: DWCMatchedCallback */
void func_arm9_020DE3E0(s32 error, s32 cancel)
{
    s32 i;
    u32 aids;

    if (error != 0) {
        return;
    }
    if (cancel == 0) {
        sub_020a8a44(func_arm9_020DE010);
        sub_020a8a24(func_arm9_020DDFF4);
        D_021FA884->pings = 0;
        aids = sub_0209d048();
        for (i = 0; i < 16; i++) {
            if (aids & (1 << i)) {
                if (i != sub_0209d0f0()) {
                    sub_020a8b14(i, &D_021FA884->recv, sizeof(D_021FA884->recv));
                    sub_020a8944(i, 15000);
                    D_021FA884->partnerAid = i;
                } else {
                    D_021FA884->ownAid = i;
                }
            }
        }
        D_021FA884->matched = 1;
    } else {
        D_021FA884->matched = 2;
    }
}

/* 0x020DE4D4: DWCEvalPlayerCallback. param: the WirelessState; the nearer the grade, the better, another key = never */
s32 func_arm9_020DE4D4(s32 i, void *param)
{
    WirelessState *state = param;
    s32 mode = sub_020a7e4c(i, "gmode", -1);
    s32 grade = sub_020a7e4c(i, "grade", -1);
    s32 d;

    if (state == 0) {
        return -1;
    }
    if (mode == -1 || grade == -1) {
        return -1;
    }
    if (state->key != mode) {
        return -1;
    }
    d = state->key2 - grade;
    if (d < 0) {
        d *= -1;
    }
    if (d > 0x7fffff) {
        d = 0x7fffff;
    }
    return 0x7fffff - d;
}
