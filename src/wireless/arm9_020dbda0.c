/* Merged source file: arm9 0x020DBDA0-0x020DC448, 23 functions, with the file's own variables.
 * The session behind the wireless code: one interface for local wireless and Nintendo Wi-Fi Connection. The functions of the
 * running kind come from a table (WirelessInterface); without one the calls return 0.
 *   .bss 0x021FA820-0x021FA878 */
#include "types.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_i.h"
#include "shared/globals.h"
#include "shared/globals_h.h"
#include "shared/structs_h.h"
#include "shared/heap.h"

/* ---- functions of this file ---- */

void *func_arm9_020DBDA0(u32 size, s32 align);
void func_arm9_020DBE10(void *block);
void func_arm9_020DBE38(s32 id);
void func_arm9_020DBE7C(void);
void func_arm9_020DBEBC(void);
void func_arm9_020DBEFC(s32 id);
s32 func_arm9_020DBF34(s32 mode, s32 bufferSize);
u32 func_arm9_020DC004(void);
s32 func_arm9_020DC018(s32 command, s32 value);
s32 func_arm9_020DC0A0(void);
s32 func_arm9_020DC0D4(s32 what);
void func_arm9_020DC114(void *src, s32 size);
s32 func_arm9_020DC194(void);
u32 func_arm9_020DC1C8(s32 i, void *out);
s32 func_arm9_020DC204(void *text, s32 length);
s32 func_arm9_020DC28C(void *roster);
u32 func_arm9_020DC2CC(void);
void func_arm9_020DC300(void *fn);
s32 func_arm9_020DC334(const void *data, s32 size, s32 tag);
u32 func_arm9_020DC378(void);
void *func_arm9_020DC3AC(void);
void func_arm9_020DC3C8(void);
void func_arm9_020DC424(void);

/* ---- variables ---- */

WirelessRoot D_021FA820;
FriendName D_021FA828;                  /* own name */
u8 D_021FA838[0x40];                    /* own bytes that the partners get */

/* 0x020DBDA0 */
void *func_arm9_020DBDA0(u32 size, s32 align)
{
    void *block = HeapAlloc(size, align);

    sub_02007528(block, 0, size);
    return block;
}

/* 0x020DBE10 */
void func_arm9_020DBE10(void *block)
{
    HeapFree(block);
}

/* 0x020DBE38 */
void func_arm9_020DBE38(s32 id)
{
    func_arm9_020DC424();
    if (id < 0) {
        id = 0;
    }
    if (id > 0xff) {
        id = 0xff;
    }
    D_021FA820.session->state.id = id;
    D_021FA820.session->state.key = 0;
    D_021FA820.session->state.key2 = 0;
}

/* 0x020DBE7C */
void func_arm9_020DBE7C(void)
{
    WirelessSession *session = D_021FA820.session;

    u32 ok = (session != 0);
    if (ok && session->functions != 0 && session->functions->update != 0) {
        session->functions->update(&session->state);
    }
}

/* 0x020DBEBC */
void func_arm9_020DBEBC(void)
{
    WirelessSession *session = D_021FA820.session;

    u32 ok = (session != 0);
    if (ok && session->functions != 0 && session->functions->end != 0) {
        session->functions->end(&session->state);
    }
}

/* 0x020DBEFC */
void func_arm9_020DBEFC(s32 id)
{
    WirelessSession *session = D_021FA820.session;
    u32 ok = (session != 0);

    if (!ok) {
        return;
    }
    if (id < 0) {
        id = 0;
    }
    if (id > 0xff) {
        id = 0xff;
    }
    session->state.id = id;
}

/* 0x020DBF34 */
s32 func_arm9_020DBF34(s32 mode, s32 bufferSize)
{
    const void *functions;
    WirelessSession *session;

    if (D_021FA820.session->state.step != 0) {
        return 0;
    }
    switch (mode) {
    default:
        return 0;
    case 0:
        functions = 0;
        break;
    case 1:
        functions = sub_020de564();
        break;
    case 2:
        functions = sub_020dd364();
        break;
    }
    D_021FA820.session->functions = functions;
    D_021FA820.session->mode = mode;
    session = D_021FA820.session;
    session->state.online = (mode == 2);
    if (bufferSize > 0) {
        sub_020dd19c(&D_021FA820.session->state, bufferSize);
    } else {
        sub_020dd21c(&D_021FA820.session->state);
    }
    return 1;
}

/* 0x020DC004 */
u32 func_arm9_020DC004(void)
{
    return D_021FA820.session->mode;
}

/* 0x020DC018 */
s32 func_arm9_020DC018(s32 command, s32 value)
{
    WirelessSession *session;

    if (command >= 0xc) {
        return 0;
    }
    if (command == 1) {
        D_021FA820.session->state.key = value;
    }
    if (command == 2 || command == 3) {
        D_021FA820.session->state.key2 = 0;
    }
    if (command == 9 || command == 10) {
        D_021FA820.session->state.key2 = value;
    }
    session = D_021FA820.session;
    if (session->functions != 0 && session->functions->command != 0) {
        session->functions->command(&session->state, command, value);
    }
    return 1;
}

/* 0x020DC0A0 */
s32 func_arm9_020DC0A0(void)
{
    s32 level = 0;
    WirelessSession *session = D_021FA820.session;

    if (session->functions != 0 && session->functions->linkLevel != 0) {
        level = session->functions->linkLevel(&session->state);
    }
    return level;
}

/* 0x020DC0D4 */
s32 func_arm9_020DC0D4(s32 what)
{
    WirelessSession *session;
    const WirelessInterface *functions;
    s32 r = 0;

    if (what > 0xd) {
        return r;
    }
    session = D_021FA820.session;
    functions = session->functions;
    if (functions != 0 && functions->test != 0) {
        r = functions->test(&session->state, what);
    }
    return r;
}

/* 0x020DC114 */
void func_arm9_020DC114(void *src, s32 size)
{
    WirelessSession *session;

    if (size < 0 || size >= 0x40) {
        size = 0;
    }
    sub_02007528(D_021FA838, 0, 0x40);
    D_021FA820.infoSize = size;
    if (D_021FA820.infoSize != 0) {
        sub_020075bc(src, D_021FA838, D_021FA820.infoSize);
    }
    session = D_021FA820.session;
    if (session->functions != 0 && session->functions->setInfo != 0) {
        session->functions->setInfo(&session->state, src, size);
    }
}

/* 0x020DC194 */
s32 func_arm9_020DC194(void)
{
    WirelessSession *session = D_021FA820.session;

    if (session->functions != 0 && session->functions->count != 0) {
        return session->functions->count(&session->state);
    }
    return 0;
}

/* 0x020DC1C8 */
u32 func_arm9_020DC1C8(s32 i, void *out)
{
    WirelessSession *session = D_021FA820.session;

    if (session->functions != 0 && session->functions->entry != 0) {
        return session->functions->entry(&session->state, i, out);
    }
    return 0;
}

/* 0x020DC204 */
s32 func_arm9_020DC204(void *text, s32 length)
{
    WirelessSession *session;

    sub_02007528(&D_021FA828, 0, 0x10);
    if (length < 0) {
        return 1;
    }
    if (length > 7) {
        length = 7;
    }
    sub_020dd0ac(&D_021FA828, text, length, D_021FA820.session->state.id);
    session = D_021FA820.session;
    if (session->functions != 0 && session->functions->setName != 0) {
        return session->functions->setName(&session->state, text, length);
    }
    return 0;
}

/* 0x020DC28C */
s32 func_arm9_020DC28C(void *roster)
{
    WirelessSession *session;
    const WirelessInterface *functions;

    if (roster == 0) {
        return 0;
    }
    session = D_021FA820.session;
    functions = session->functions;
    if (functions != 0 && functions->setRoster != 0) {
        return functions->setRoster(&session->state, roster);
    }
    return 0;
}

/* 0x020DC2CC */
u32 func_arm9_020DC2CC(void)
{
    WirelessSession *session = D_021FA820.session;

    if (session->functions != 0 && session->functions->lastError != 0) {
        return session->functions->lastError(&session->state);
    }
    return 0;
}

/* 0x020DC300 */
void func_arm9_020DC300(void *fn)
{
    WirelessSession *session = D_021FA820.session;

    if (session->functions != 0 && session->functions->receive != 0) {
        session->functions->receive(&session->state, fn);
    }
}

/* 0x020DC334 */
s32 func_arm9_020DC334(const void *data, s32 size, s32 tag)
{
    WirelessSession *session = D_021FA820.session;

    if (session->functions != 0 && session->functions->send != 0) {
        return session->functions->send(&session->state, data, size, tag);
    }
    return 0;
}

/* 0x020DC378 */
u32 func_arm9_020DC378(void)
{
    WirelessSession *session = D_021FA820.session;

    if (session->functions != 0 && session->functions->isSending != 0) {
        return session->functions->isSending(&session->state);
    }
    return 0;
}

/* 0x020DC3AC */
void *func_arm9_020DC3AC(void)
{
    return sub_020dd25c(&D_021FA820.session->state);
}

/* 0x020DC3C8 */
void func_arm9_020DC3C8(void)
{
    WirelessSession *session = D_021FA820.session;

    if (session == 0) return;
    session->mode = 0;
    session->functions = 0;
    session->state.online = 0;
    session->state.isChild = 0;
    session->state.unk0_2 = 0;
    session->state.unk0_3 = 0;
    session->state.id = 0;
    session->state.step = 0;
    session->state.buffer = 0;
    session->state.bufferSize = 0;
}

/* 0x020DC424 */
void func_arm9_020DC424(void)
{
    D_021FA820.session = func_arm9_020DBDA0(0x1c, 0x20);
    func_arm9_020DC3C8();
}
