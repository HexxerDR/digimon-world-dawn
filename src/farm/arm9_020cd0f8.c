/* arm9 0x020CD0F8-0x020CE934, 52 functions: the four farms (members, items, name, training) and reading the
 * files in /dat/ec. Written by hand from the slice farm_020cd0f8.c and src\arm9\func_<ADDR>.c; functions are in ROM
 * order.
 *   .rodata 0x0211C044-0x0211C050, .data 0x0212D504-0x0212D54C. Flag: -str noreuse ("/dat/ec/" stands twice)
 * Edge in front: 0x020CE040 reaches 0x0211C044 by a literal of its own; in one file with 0x0211C03C the compiler uses that start
 * instead (compiled as a test). Edge behind: string literals stand behind the variables of their file, and here they stand in
 * front of the two tables of arm9_020ce934.c. */
#include "types.h"
#include "shared/arm9_args.h"
#include "shared/arm9_game.h"
#include "shared/arm9_game_b.h"
#include "shared/arm9_game_c.h"
#include "shared/arm9_game_d.h"
#include "shared/arm9_game_e.h"
#include "shared/arm9_game_g.h"
#include "shared/arm9_game_h.h"
#include "shared/arm9_lib.h"
#include "shared/arm9_lib_b.h"
#include "shared/arm9_lib_c.h"
#include "shared/globals.h"
#include "shared/globals_e.h"
#include "shared/globals_f.h"
#include "shared/globals_h.h"
#include "shared/structs_h.h"

#define FARMS 4
#define FARM_ITEMS 8
#define FARM_MEMBERS 8
#define ITEMS 50
#define DIGIMON 40

/* the object of 0203E4F4 */
typedef struct {
    u8 pad0[0x5a];
    s16 unk5A;
} FieldTask;

typedef struct {
    u8 group[6];
} GroupMap;

typedef struct {
    u8 weight[5];
} GroupWeights;

static const GroupWeights data_0211C044 = { { 1, 2, 4, 6, 10 } };       /* food that one of a group needs */
static const GroupMap data_0211C049 = { { 0, 1, 2, 3, 4, 3 } };         /* group of a Digimon by its stage */

/* space of a farm after 0 to 3 extensions */
static s8 data_0212D504[4] = { 8, 16, 24, 32 };

s32 func_arm9_020CD744(s32 member);
s32 func_arm9_020CD834(s32 member, SaveFarm *farm);
SaveFarm *func_arm9_020CDA0C(s32 item);
s32 func_arm9_020CDA6C(SaveFarm *farm);
s32 func_arm9_020CDA84(SaveFarm *farm, SaveItem *items);
void func_arm9_020CDBC8(SaveFarm *farm);
DigimonData *func_arm9_020CDC34(void *list, s32 id);
s32 func_arm9_020CDC7C(SaveFarm *farm);
SaveItem *func_arm9_020CDDA0(SaveItem *items, s32 id);
s32 func_arm9_020CDDD4(SaveItem *items, s32 id);

/* 0x020CD0F8 */
void func_arm9_020CD0F8(void)
{
    s32 i;

    for (i = 0; i < FARMS; i++) {
        g_021357C8.farms[i].id = 0;
    }
}

/* 0x020CD124: the number of farms in use */
s32 func_arm9_020CD124(void)
{
    s32 i;

    for (i = 0; i < FARMS && g_021357C8.farms[i].id != 0; i++) {
    }
    return i;
}

/* 0x020CD158 */
SaveFarm *func_arm9_020CD158(s32 i)
{
    if (i < 0 || i >= FARMS) {
        return 0;
    }
    return &g_021357C8.farms[i];
}

/* 0x020CD184: sets up the next farm */
s32 func_arm9_020CD184(void)
{
    s32 i;
    s32 j;
    s32 k;
    SaveFarm *farm;

    for (i = 0; i < FARMS && g_021357C8.farms[i].id != 0; i++) {
    }
    if (i < 0 || i >= FARMS) {
        return -1;
    }
    farm = func_arm9_020CD158(i);
    sub_02007528(farm, 0, sizeof(SaveFarm));
    farm->id = sub_0202e9d0();
    farm->unk4 = g_021357C8.unk234;
    farm->name[0] = 0xffff;
    farm->unk1C = 0;
    farm->unk1D = 0;
    farm->unk23 = 4;
    farm->unk24 = data_0212D504[0];
    for (j = 0; j < FARM_ITEMS; j++) {
        farm->items[j] = 0;
    }
    for (k = 0; k < FARM_MEMBERS; k++) {
        farm->members[k] = 0;
    }
    farm->unk28 = 0;
    farm->unk2C = 0;
    return i;
}

/* 0x020CD26C */
void func_arm9_020CD26C(SaveFarm *farm, const u16 *name)
{
    s32 n;
    u32 first;
    s32 i;

    sub_02007444(0, farm->name, sizeof(farm->name));
    first = name[0];
    n = 0;
    if (first != 0xffff) {
        do {
            n++;
        } while (name[n] != 0xffff);
    }
    i = 0;
    if (first != 0xffff) {
        do {
            farm->name[i] = name[i];
            i++;
        } while (name[i] != 0xffff);
    }
    farm->name[i] = 0x5e;
    farm->name[i + 1] = 0xffff;
}

/* 0x020CD308 */
u16 *func_arm9_020CD308(SaveFarm *farm)
{
    return farm->name;
}

/* 0x020CD310: can the farm be extended? what: 0 members, 1 space */
s32 func_arm9_020CD310(SaveFarm *farm, s32 what)
{
    s32 i;

    if (farm->unk1C == 0) {
        return 0;
    }
    switch (what) {
    case 0:
        if (farm->unk23 < sub_020ccfec(farm->unk1C)) {
            return 1;
        }
        break;
    case 1:
        for (i = 0; i < 3; i++) {
            if (data_0212D504[i] == farm->unk24) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* 0x020CD38C */
s32 func_arm9_020CD38C(SaveFarm *farm, s32 what)
{
    s32 i;

    if (func_arm9_020CD310(farm, what) == 0) {
        return 0;
    }
    switch (what) {
    case 0:
        farm->unk23++;
        return 1;
    case 1:
        for (i = 0; i < 3; i++) {
            if (data_0212D504[i] == farm->unk24) {
                farm->unk24 = data_0212D504[i + 1];
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* 0x020CD41C */
s32 func_arm9_020CD41C(SaveFarm *farm, s32 n)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    if (n < 0 || n >= 9) {
        return 0;
    }
    if (farm->unk2C & (1 << n)) {
        return 0;
    }
    farm->unk2C |= 1 << n;
    return 1;
}

/* 0x020CD468 */
s32 func_arm9_020CD468(SaveFarm *farm)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->unk2C;
}

/* 0x020CD480 */
s32 func_arm9_020CD480(SaveFarm *farm, s32 n)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    if (n < 0 || n >= 17) {
        return 0;
    }
    if (farm->unk28 & (1 << n)) {
        return 0;
    }
    farm->unk28 |= 1 << n;
    return 1;
}

/* 0x020CD4CC */
s32 func_arm9_020CD4CC(SaveFarm *farm)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->unk28;
}

/* 0x020CD4E4 */
void func_arm9_020CD4E4(SaveFarm *farm, s32 v)
{
    if (farm == 0 || farm->id == 0) {
        return;
    }
    if (v < 0 || v >= 9) {
        return;
    }
    farm->unk1D = v;
}

/* 0x020CD50C */
s32 func_arm9_020CD50C(SaveFarm *farm)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->unk1D;
}

/* 0x020CD524 */
s32 func_arm9_020CD524(SaveFarm *farm)
{
    s32 i;
    s32 count;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    count = 0;
    for (i = 1; i < 9; i++) {
        if (farm->unk2C & (1 << i)) {
            count++;
        }
    }
    return count;
}

/* 0x020CD560 */
void func_arm9_020CD560(SaveFarm *farm, s32 v)
{
    if (farm == 0 || farm->id == 0) {
        return;
    }
    if (v < 0 || v >= 17) {
        return;
    }
    farm->unk1C = v;
}

/* 0x020CD588 */
s32 func_arm9_020CD588(SaveFarm *farm)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->unk1C;
}

/* 0x020CD5A0 */
s32 func_arm9_020CD5A0(SaveFarm *farm)
{
    s32 i;
    s32 count;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    count = 0;
    for (i = 1; i < 17; i++) {
        if (farm->unk28 & (1 << i)) {
            count++;
        }
    }
    return count;
}

/* 0x020CD5DC */
s32 func_arm9_020CD5DC(SaveFarm *farm)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->unk23;
}

/* 0x020CD5F4: the number of members */
s32 func_arm9_020CD5F4(SaveFarm *farm)
{
    s32 i;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < FARM_MEMBERS; i++) {
        if (farm->members[i] == 0) {
            break;
        }
    }
    return i;
}

/* 0x020CD630: puts a Digimon on the farm */
s32 func_arm9_020CD630(SaveFarm *farm, s32 member)
{
    DigimonData *digimon;
    s32 i;
    s32 capacity;
    s32 where;

    if (farm == 0 || farm->id == 0 || member == 0) {
        return 0;
    }
    for (i = 0; i < FARM_MEMBERS && farm->members[i] != 0; i++) {
    }
    if (i == FARM_MEMBERS) {
        return 0;
    }
    capacity = func_arm9_020CD5DC(farm);
    if (i >= capacity) {
        return 0;
    }
    digimon = func_arm9_020CDC34(g_021357C8.digimon, member);
    sub_0205f204(member, 2);
    sub_0205f204(member, 1);
    sub_0205f204(member, 0);
    where = sub_02030528(member);
    switch (where) {
    case 1:
        sub_020309b4(member);
        break;
    case 0:
        func_arm9_020CD744(member);
        break;
    }
    farm->members[i] = member;
    if (sub_0202e610(farm->id, member, 0x20) != 0) {
        farm->unk70 = member;
    }
    digimon->unk11C &= 0x400;
    sub_0202e5d4(member, 2);
    sub_0203383c(member, 0);
    return 1;
}

/* 0x020CD744: takes a Digimon off its farm; the farm's number or -1 */
s32 func_arm9_020CD744(s32 member)
{
    s32 i;
    SaveFarm *farm;
    s32 j;

    if (member == 0) {
        return 0;
    }
    i = func_arm9_020CD834(member, g_021357C8.farms);
    if (i == -1) {
        return -1;
    }
    farm = &g_021357C8.farms[i];
    for (j = 0; j < FARM_MEMBERS; j++) {
        if (member == farm->members[j]) {
            break;
        }
    }
    if (j == FARM_MEMBERS) {
        return -1;
    }
    if (member == farm->unk70) {
        sub_0202e678(farm->id, 0x20);
        farm->unk70 = 0;
    }
    for (; j < FARM_MEMBERS - 1; j++) {
        farm->members[j] = farm->members[j + 1];
    }
    farm->members[j] = 0;
    return i;
}

/* 0x020CD7FC: the farm a Digimon is on */
SaveFarm *func_arm9_020CD7FC(s32 member)
{
    s32 i = func_arm9_020CD834(member, g_021357C8.farms);

    if (i < 0 || i > FARMS) {
        return 0;
    }
    return &g_021357C8.farms[i];
}

/* 0x020CD834 */
s32 func_arm9_020CD834(s32 member, SaveFarm *farm)
{
    s32 i;
    s32 j;

    if (member == 0) {
        return -1;
    }
    for (i = 0; i < FARMS; i++, farm++) {
        if (farm->id != 0) {
            for (j = 0; j < FARM_MEMBERS; j++) {
                if (member == farm->members[j]) {
                    return i;
                }
            }
        }
    }
    return -1;
}

/* 0x020CD894: puts an item on the farm */
s32 func_arm9_020CD894(SaveFarm *farm, s32 item)
{
    s32 i;
    s32 space;
    s32 used;

    if (farm == 0 || farm->id == 0 || item == 0) {
        return 0;
    }
    if (func_arm9_020CDA0C(item) != 0) {
        return 0;
    }
    for (i = 0; i < FARM_ITEMS && farm->items[i] != 0; i++) {
    }
    if (i == FARM_ITEMS) {
        return 0;
    }
    space = func_arm9_020CDA6C(farm);
    used = func_arm9_020CDA84(farm, g_021357C8.items);
    if (used + func_arm9_020CDDD4(g_021357C8.items, item) > space) {
        return 0;
    }
    farm->items[i] = item;
    if (sub_0202e610(farm->id, 0, 0x40) > 0) {
        farm->unk74 = func_arm9_020CDDA0(g_021357C8.items, item)->id;
    }
    func_arm9_020CDBC8(farm);
    return 1;
}

/* 0x020CD978: takes an item off its farm */
s32 func_arm9_020CD978(s32 item)
{
    s32 i;
    SaveFarm *farm;

    if (item == 0) {
        return 0;
    }
    farm = func_arm9_020CDA0C(item);
    if (farm == 0) {
        return 0;
    }
    for (i = 0; i < FARM_ITEMS; i++) {
        if (item == farm->items[i]) {
            break;
        }
    }
    if (item == farm->unk74) {
        sub_0202e678(farm->id, 0x40);
        farm->unk74 = 0;
    }
    for (; i < FARM_ITEMS - 1; i++) {
        farm->items[i] = farm->items[i + 1];
    }
    farm->items[i] = 0;
    return 1;
}

/* 0x020CDA0C: the farm an item is on */
SaveFarm *func_arm9_020CDA0C(s32 item)
{
    s32 i;
    s32 j;
    SaveFarm *farm;

    if (item == 0) {
        return 0;
    }
    for (i = 0; i < FARMS; i++) {
        farm = func_arm9_020CD158(i);
        if (farm->id != 0) {
            for (j = 0; j < FARM_ITEMS; j++) {
                if (item == farm->items[j]) {
                    return farm;
                }
            }
        }
    }
    return 0;
}

/* 0x020CDA6C */
s32 func_arm9_020CDA6C(SaveFarm *farm)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->unk24;
}

/* 0x020CDA84: the space the farm's items take */
s32 func_arm9_020CDA84(SaveFarm *farm, SaveItem *items)
{
    s32 i;
    s32 sum;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    sum = 0;
    for (i = 0; i < FARM_ITEMS; i++) {
        if (farm->items[i] == 0) {
            break;
        }
        sum += func_arm9_020CDDD4(items, farm->items[i]);
    }
    return sum;
}

/* 0x020CDAD8 */
s32 func_arm9_020CDAD8(SaveFarm *farm)
{
    s32 i;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < FARM_ITEMS; i++) {
        if (farm->items[i] == 0) {
            break;
        }
    }
    return i;
}

/* 0x020CDB14: order of the items on a farm: the bigger first, then by id, empty ones last */
s32 func_arm9_020CDB14(s32 *first, s32 *second)
{
    s32 a = *first;
    s32 b = *second;
    SaveItem *itemA;
    SaveItem *itemB;
    s32 spaceA;
    s32 spaceB;

    if (a == 0 && b == 0) {
        return 0;
    }
    if (a == 0 && b != 0) {
        return 1;
    }
    if (a != 0 && b == 0) {
        return -1;
    }
    itemA = func_arm9_020CDDA0(g_021357C8.items, a);
    itemB = func_arm9_020CDDA0(g_021357C8.items, b);
    spaceA = sub_020ce964(itemA->kind);
    spaceB = sub_020ce964(itemB->kind);
    if (spaceA < spaceB) {
        return 1;
    }
    if (spaceA > spaceB) {
        return -1;
    }
    if ((u32)itemA->id > (u32)itemB->id) {
        return 1;
    }
    return -((u32)itemA->id < (u32)itemB->id);
}

/* the SDK's integer logarithm, used by its macro for the work space of its sort */
static inline s32 ilog2(s32 x)
{
    s32 r;
    asm { clz x, x }
    r = 31 - x;
    return r;
}

/* 0x020CDBC8 */
void func_arm9_020CDBC8(SaveFarm *farm)
{
    s32 n = FARM_ITEMS;
    s32 size;

    if (ilog2(n) <= 0) {
        size = 4;
    } else {
        size = (ilog2(n) + 1) * 4 * 2;
    }
    sub_020194ec(farm->items, FARM_ITEMS, sizeof(farm->items[0]), func_arm9_020CDB14, sub_0204a05c(size));
}

/* 0x020CDC34 */
DigimonData *func_arm9_020CDC34(void *list, s32 id)
{
    s32 i;
    DigimonData *digimon = list;
    DigimonData *p;

    if (digimon == 0) {
        return 0;
    }
    p = digimon;
    for (i = 0; i < DIGIMON; i++) {
        if (p->id != 0 && id == p->id) {
            return &digimon[i];
        }
        p++;
    }
    return 0;
}

/* 0x020CDC7C */
s32 func_arm9_020CDC7C(SaveFarm *farm)
{
    s32 i;

    if (farm == 0) {
        return 0;
    }
    for (i = 0; i < FARM_MEMBERS; i++) {
        s32 member = farm->members[i];

        if (member == 0) {
            break;
        }
        if (sub_02030c10(member) & 2) {
            return 1;
        }
    }
    return 0;
}

/* 0x020CDCC4 */
s32 func_arm9_020CDCC4(void)
{
    s32 found;
    s32 i;
    DigimonData *digimon;

    if (func_arm9_020CD124() <= 0) {
        return 0;
    }
    found = 0;
    digimon = g_021357C8.digimon;
    i = found;
    do {
        if (digimon->id != 0 && func_arm9_020CD7FC(digimon->id) != 0) {
            if ((sub_02030c20(digimon) & 0x10) == 0) {
                found = 1;
                break;
            }
        }
        i++;
        digimon++;
    } while (i < DIGIMON);
    return found;
}

/* 0x020CDD2C */
s32 func_arm9_020CDD2C(void)
{
    s32 i;
    u8 found = 0;

    for (i = 0; i < DIGIMON; i++) {
        if (g_021357C8.digimon[i].id != 0) {
            if ((sub_02030c20(&g_021357C8.digimon[i]) & 2) != 0) {
                found |= 1;
            }
            if ((sub_02030c20(&g_021357C8.digimon[i]) & 4) != 0) {
                found |= 2;
            }
        }
    }
    return found != 0;
}

/* 0x020CDDA0 */
SaveItem *func_arm9_020CDDA0(SaveItem *items, s32 id)
{
    s32 i;

    for (i = 0; i < ITEMS; i++) {
        if (id == items[i].id) {
            return &items[i];
        }
    }
    return 0;
}

/* 0x020CDDD4: the space an item takes */
s32 func_arm9_020CDDD4(SaveItem *items, s32 id)
{
    SaveItem *item = func_arm9_020CDDA0(items, id);

    if (id == 0) {
        return 0;
    }
    if (item->id == 0) {
        return 0;
    }
    return sub_020ce964(item->kind);
}

/* 0x020CDE08 */
s32 func_arm9_020CDE08(SaveItem *items, s32 id)
{
    SaveItem *item = func_arm9_020CDDA0(items, id);

    if (id == 0) {
        return -1;
    }
    if (item->id == 0) {
        return -1;
    }
    return sub_020ce934(item->kind);
}

/* 0x020CDE3C: makes a new item; its id or 0 */
s32 func_arm9_020CDE3C(u16 kind)
{
    s32 i;
    SaveItem *item;

    for (i = 0; i < ITEMS; i++) {
        if (g_021357C8.items[i].id == 0) {
            break;
        }
    }
    if (i == ITEMS) {
        return 0;
    }
    item = &g_021357C8.items[i];
    g_021357C8.items[i].id = sub_0202e9d0();
    item->kind = kind;
    return g_021357C8.items[i].id;
}

/* 0x020CDEA4: throws an item away */
s32 func_arm9_020CDEA4(s32 id)
{
    s32 i;

    func_arm9_020CD978(id);
    for (i = 0; i < ITEMS; i++) {
        if (id == g_021357C8.items[i].id) {
            break;
        }
    }
    if (i == ITEMS) {
        return 0;
    }
    for (; i < ITEMS - 1; i++) {
        g_021357C8.items[i] = g_021357C8.items[i + 1];
    }
    g_021357C8.items[i].id = 0;
    return 1;
}

/* 0x020CDF4C: the food the farm's items give */
s32 func_arm9_020CDF4C(SaveFarm *farm, SaveItem *items)
{
    s32 sum;
    s32 i;
    ItemEffect *effect;
    Entry021397C4 *work;

    sum = 0;
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < FARM_ITEMS && farm->items[i] != 0; i++) {
        effect = sub_020ce9f4(func_arm9_020CDDA0(items, farm->items[i])->kind);
        if (sub_020cec20(effect->kind) == 4) {
            sum += effect->value;
        }
    }
    if (sub_0202eafc(0xc4b) != 0) {
        for (i = 0; i < 8; i++) {
            work = sub_020344b0(i);
            if (work == 0) {
                break;
            }
            if (farm != func_arm9_020CD158(work->unk0)) {
                continue;
            }
            effect = sub_020ce9f4(work->unk8);
            if (sub_020cec20(effect->kind) != 4) {
                continue;
            }
            if (work->unkC == 2) {
                sum += effect->value;
            } else if (work->unkC == 3) {
                sum += effect->value2;
            }
        }
    }
    return sum;
}

/* 0x020CE040: the food the farm's members need: counts and needs per group, and the sum */
s32 func_arm9_020CE040(SaveFarm *farm, void *digimon, s32 *counts, s32 *needs)
{
    GroupMap groups = data_0211C049;
    GroupWeights weights = data_0211C044;
    s32 i;
    s32 sum;
    DigimonData *member;
    s32 k;

    for (i = 0; i < 5; i++) {
        counts[i] = 0;
        needs[i] = 0;
    }
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (k = 0; k < FARM_MEMBERS && farm->members[k] != 0; k++) {
        member = func_arm9_020CDC34(digimon, farm->members[k]);
        if ((sub_02030c20(member) & 0x14) == 0) {
            counts[groups.group[member->stage]]++;
        }
    }
    sum = 0;
    for (i = 0; i < 5; i++) {
        needs[i] = weights.weight[i] * counts[i];
        sum += needs[i];
    }
    return sum;
}

/* 0x020CE180: the training result per type in percent, and the mean */
s32 func_arm9_020CE180(SaveFarm *farm, void *digimon, SaveItem *items, s32 *result)
{
    s32 counts[5];
    s32 needs[5];
    s8 *base;
    s32 food;
    s32 need;
    float ratio;
    s32 bonus;
    s32 flag;
    s32 i;
    s32 sum;

    base = sub_020cd0e8(func_arm9_020CD50C(farm));
    food = func_arm9_020CDF4C(farm, items);
    need = func_arm9_020CE040(farm, digimon, counts, needs);
    if (need <= 0 || food == need) {
        ratio = 1.0f;
    } else {
        ratio = (float)food / (float)need;
    }
    if (ratio > 2.0f) {
        bonus = 30;
    } else if (ratio > 1.5f) {
        bonus = 20;
    } else if (ratio > 1.0f) {
        bonus = 10;
    } else if (1.0f == ratio) {
        bonus = 0;
    } else if (ratio > 0.5f) {
        bonus = -10;
    } else {
        bonus = -20;
    }
    flag = func_arm9_020CDC7C(farm);
    sum = 0;
    for (i = 0; i < 8; i++) {
        result[i] = bonus + (base[i] + 100);
        if (flag != 0) {
            result[i] = result[i] * 140 / 100;
        }
        sum += result[i];
    }
    return sum / 8;
}

/* 0x020CE2E0: how well the farm is fed, 0 (best) to 5, or -1 without members */
s32 func_arm9_020CE2E0(SaveFarm *farm, void *digimon, SaveItem *items)
{
    s32 counts[5];
    s32 needs[5];
    s32 need;
    s32 food;
    float ratio;

    need = func_arm9_020CE040(farm, digimon, counts, needs);
    if (need == 0) {
        return -1;
    }
    food = func_arm9_020CDF4C(farm, items);
    if (food == need) {
        return 3;
    }
    ratio = (float)food / (float)need;
    if (ratio > 2.0f) {
        return 0;
    }
    if (ratio > 1.5f) {
        return 1;
    }
    if (ratio > 1.0f) {
        return 2;
    }
    if (ratio == 1.0f) {
        return 3;
    }
    if (ratio > 0.5f) {
        return 4;
    }
    return 5;
}

/* 0x020CE3C0: the experience per type: the training's plus the items', and the sum */
s32 func_arm9_020CE3C0(SaveFarm *farm, SaveItem *items, s32 *result)
{
    s32 i;
    s32 j;
    s32 k;
    s32 sum;
    SaveItem *item;
    ItemEffect *effect;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        result[i] = sub_020cd0cc(farm->unk1C, i);
    }
    for (i = 0; i < FARM_ITEMS; i++) {
        if (farm->items[i] == 0) {
            break;
        }
        item = func_arm9_020CDDA0(items, farm->items[i]);
        if (item == 0 || item->id == 0) {
            break;
        }
        effect = sub_020ce9f4(item->kind);
        if (effect == 0) {
            break;
        }
        switch (effect->kind) {
        case 0x312:
            result[0] += effect->value;
            break;
        case 0x313:
            result[1] += effect->value;
            break;
        case 0x314:
            result[2] += effect->value;
            break;
        case 0x315:
            result[3] += effect->value;
            break;
        case 0x316:
            result[4] += effect->value;
            break;
        case 0x317:
            result[5] += effect->value;
            break;
        case 0x318:
            result[6] += effect->value;
            break;
        case 0x319:
            result[7] += effect->value;
            break;
        case 0x31a:
            for (j = 0; j < 8; j++) {
                result[j] += effect->value;
            }
            break;
        }
    }
    sum = 0;
    for (k = 0; k < 8; k++) {
        sum += result[k];
    }
    return sum;
}

/* 0x020CE564: is there food enough? */
s32 func_arm9_020CE564(s32 i)
{
    s32 counts[5];
    s32 needs[5];
    SaveFarm *farm;
    s32 food;

    farm = func_arm9_020CD158(i);
    if (farm == 0) {
        return 1;
    }
    food = func_arm9_020CDF4C(farm, g_021357C8.items);
    return func_arm9_020CE040(farm, g_021357C8.digimon, counts, needs) <= food;
}

/* 0x020CE5BC: one round of training on all farms */
void func_arm9_020CE5BC(void *digimon)
{
    s32 exp[8];
    s32 percent[8];
    s32 gains[8];
    s32 farms;
    s32 i;
    s32 j;
    SaveFarm *farm;
    s32 k;
    DigimonData *member;
    s32 members;
    DigimonData *p;
    s32 levels;
    s32 old;

    if (digimon != 0) {
        sub_020075bc(g_021357C8.digimon, digimon, sizeof(g_021357C8.digimon));
    }
    farms = func_arm9_020CD124();
    for (i = 0; i < farms; i++) {
        farm = func_arm9_020CD158(i);
        members = func_arm9_020CD5F4(farm);
        func_arm9_020CE180(farm, g_021357C8.digimon, g_021357C8.items, percent);
        func_arm9_020CE3C0(farm, g_021357C8.items, exp);
        for (k = 0; k < members; k++) {
            if (farm->members[k] == 0) {
                break;
            }
            member = sub_02032ae4(farm->members[k]);
            if (member != 0 && member->unk1A < 8) {
                for (j = 0; j < 8; j++) {
                    sub_020cf284(j, member, exp[j] * percent[member->unk1A] / 100);
                }
            }
        }
    }
    p = g_021357C8.digimon;
    for (i = 0; i < DIGIMON; i++, p++) {
        if (p->id != 0 && (sub_02030c20(p) & 4) == 0) {
            old = p->level;
            for (j = 0; j < 8; j++) {
                gains[j] = p->unkA0[j];
            }
            levels = sub_02055bd0(p, gains);
            p->level += levels;
            if (levels > 0) {
                sub_02055c90(old, p->level);
            }
            if (p->unk11C & 0xc00) {
                sub_0202e5f0(p->id, 0xc000);
            } else {
                p->unk11C += 0x4000;
                if ((p->unk11C & 0xc000) == 0xc000) {
                    sub_020cef34(5, p, 2, -1, 0, 0);
                    sub_0202e5f0(p->id, 0xc000);
                }
            }
            sub_0202e5f0(p->id, 0xc00);
            p->unk72 = 0;
            for (j = 0; j < 8; j++) {
                p->unkA0[j] = 0;
            }
        }
    }
    sub_02033d10();
}

/* 0x020CE7EC: row of the table of places */
void *func_arm9_020CE7EC(u16 i)
{
    u8 (*table)[8] = sub_0204a05c(0x868);

    sub_0207dcd0("/dat/ec/enctbl.bin", table);
    return table[i];
}

/* 0x020CE81C */
s16 *func_arm9_020CE81C(u16 id)
{
    char name[0x14];
    char path[0x40];

    if (id != D_02134BE4) {
        sub_02004934(name, "e%03d.bin", id);
        sub_0207df58(path, "/dat/ec/", name);
        sub_0207dcd0(path, &D_0213D5AC);
        D_02134BE4 = id;
    }
    return &D_0213D5AC.count;
}

/* 0x020CE888 */
void *func_arm9_020CE888(u16 id)
{
    char name[0x14];
    char path[0x40];

    if (id != D_02134BE0) {
        sub_02004934(name, "i%03d.bin", id / 20);
        sub_0207df58(path, "/dat/ec/", name);
        sub_0207dcd0(path, D_0213D328);
        D_02134BE0 = id;
    }
    return D_0213D328 + (id % 20) * 32;
}

/* 0x020CE924 */
s32 func_arm9_020CE924(void)
{
    FieldTask *task = sub_0203e4f4();

    return task->unk5A;
}

