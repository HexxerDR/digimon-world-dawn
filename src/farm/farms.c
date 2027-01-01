/* arm9 0x020CD0F8-0x020CE934, 52 functions. Tables at 0x0211C044-0x0211C050 and 0x0212D504, strings up to 0x0212D54C.
 *   Farm_       the four farms: members, goods, boards, food, growth, training
 *   Goods_      the goods that the player has
 *   Encounter_  reads the files in /dat/ec: random enemies and what they drop
 *
 * Compiled with -str noreuse ("/dat/ec/" stands twice in the ROM). How the ends of the file are known: 0x020CE040 reaches
 * 0x0211C044 directly, and the compiler would go from 0x0211C03C if that table were in the same file. Behind it, the strings of a
 * file stand behind its variables, and here they stand in front of the two tables of farm_goods.c. */
#include "types.h"
#include "shared/battle.h"
#include "shared/digimon.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/script.h"
#include "shared/text.h"

/* ---- constants ---- */

/* Farm_CanExpand: how often the space of a farm can be raised */
#define SPACE_EXPANSIONS 3

/* The members are counted in five groups for their food, by STAGE_... */
#define FOOD_GROUPS 5

/* ---- types ---- */

/* The task of the scripts (Script_GetTask), only the part that this file uses */
typedef struct ScriptTask {
    u8 pad0[0x5a];
    s16 enemyCount;         /* 0x5a: how many enemies the next random battle shall have, by ov00 0x022049C4 */
} ScriptTask;

typedef struct FoodGroupMap {
    u8 group[6];
} FoodGroupMap;

typedef struct FoodNeeds {
    u8 perDigimon[FOOD_GROUPS];
} FoodNeeds;

/* ---- tables ---- */

/* 0x0211C044 food in Kg that one Digimon of a group needs in a day */
static const FoodNeeds sFoodNeeds = { { 1, 2, 4, 6, 10 } };

/* 0x0211C049 group of a Digimon by its stage: STAGE_..., the sixth one counts as Ultimate */
static const FoodGroupMap sFoodGroups = {
    { STAGE_IN_TRAINING, STAGE_ROOKIE, STAGE_CHAMPION, STAGE_ULTIMATE, STAGE_MEGA, STAGE_ULTIMATE }
};

/* 0x0212D504 space for goods on a farm after 0 to 3 extensions */
static s8 sFarmSpaces[SPACE_EXPANSIONS + 1] = { 8, 16, 24, 32 };

/* ---- functions of this file (the others stand in the shared headers) ---- */

void Farm_SortGoods(SaveFarm *farm);
s32 Farm_HasGuest(SaveFarm *farm);

/* ---- functions ---- */

/* 0x020CD0F8 makes all farms free */
void Farm_ClearAll(void)
{
    s32 i;

    for (i = 0; i < SAVE_FARM_COUNT; i++) {
        gSaveData.farms[i].id = 0;
    }
}

/* 0x020CD124 the number of farms the player has */
s32 Farm_Count(void)
{
    s32 i;

    for (i = 0; i < SAVE_FARM_COUNT && gSaveData.farms[i].id != 0; i++) {
    }
    return i;
}

/* 0x020CD158 a farm by its place, 0 = no such place. Whether the player has it is not asked. */
void *Farm_Get(s32 index)
{
    if (index < 0 || index >= SAVE_FARM_COUNT) {
        return 0;
    }
    return &gSaveData.farms[index];
}

/* 0x020CD184 sets up the next farm: no name, four members, the smallest space, no boards. Its place, -1 = there are four already */
s32 Farm_Create(void)
{
    s32 index;
    s32 i;
    s32 k;
    SaveFarm *farm;

    for (index = 0; index < SAVE_FARM_COUNT && gSaveData.farms[index].id != 0; index++) {
    }
    if (index < 0 || index >= SAVE_FARM_COUNT) {
        return -1;
    }
    farm = Farm_Get(index);
    MI_CpuFill8(farm, 0, sizeof(SaveFarm));
    farm->id = SaveData_NextId();
    farm->ownerId = gSaveData.playerId;
    farm->name[0] = LETTER_END;
    farm->terrain = 0;
    farm->bgmBoard = 0;
    farm->maxMembers = 4;
    farm->maxSpace = sFarmSpaces[0];
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        farm->goods[i] = 0;
    }
    for (k = 0; k < FARM_MEMBER_PLACES; k++) {
        farm->members[k] = 0;
    }
    farm->terrainBoards = 0;
    farm->bgmBoards = 0;
    return index;
}

/* 0x020CD26C sets the name and puts the letter LETTER_FARM behind it. The length is not checked. */
void Farm_SetName(void *saveFarm, const u16 *name)
{
    SaveFarm *farm = saveFarm;
    s32 length;
    u32 first;
    s32 i;

    MIi_CpuClear16(0, farm->name, sizeof(farm->name));
    /* The first letter stands in a variable of its own and both loops test it before they start: the ROM has other registers with
     * plain for loops. The length is counted, but nobody uses it. */
    first = name[0];
    length = 0;
    if (first != LETTER_END) {
        do {
            length++;
        } while (name[length] != LETTER_END);
    }
    i = 0;
    if (first != LETTER_END) {
        do {
            farm->name[i] = name[i];
            i++;
        } while (name[i] != LETTER_END);
    }
    farm->name[i] = LETTER_FARM;
    farm->name[i + 1] = LETTER_END;
}

/* 0x020CD308 the name */
u16 *Farm_GetName(void *saveFarm)
{
    SaveFarm *farm = saveFarm;

    return farm->name;
}

/* 0x020CD310 can the farm be extended? what: FARM_EXPAND_... A farm without a terrain board cannot. */
s32 Farm_CanExpand(SaveFarm *farm, s32 what)
{
    s32 i;

    if (farm->terrain == 0) {
        return 0;
    }
    switch (what) {
    case FARM_EXPAND_MEMBERS:
        if (farm->maxMembers < Terrain_GetMaxMembers(farm->terrain)) {
            return 1;
        }
        break;
    case FARM_EXPAND_SPACE:
        for (i = 0; i < SPACE_EXPANSIONS; i++) {
            if (sFarmSpaces[i] == farm->maxSpace) {
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* 0x020CD38C extends the farm: one more member, or the next larger space. what: FARM_EXPAND_...; 0 = not possible */
s32 Farm_Expand(SaveFarm *farm, s32 what)
{
    s32 i;

    if (Farm_CanExpand(farm, what) == 0) {
        return 0;
    }
    switch (what) {
    case FARM_EXPAND_MEMBERS:
        farm->maxMembers++;
        return 1;
    case FARM_EXPAND_SPACE:
        for (i = 0; i < SPACE_EXPANSIONS; i++) {
            if (sFarmSpaces[i] == farm->maxSpace) {
                farm->maxSpace = sFarmSpaces[i + 1];
                return 1;
            }
        }
        break;
    }
    return 0;
}

/* 0x020CD41C the farm gets a BGM board; 0 = it has it already or there is no such board */
s32 Farm_AddBgmBoard(SaveFarm *farm, s32 board)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    if (board < 0 || board >= BGM_BOARD_COUNT) {
        return 0;
    }
    if (farm->bgmBoards & (1 << board)) {
        return 0;
    }
    farm->bgmBoards |= 1 << board;
    return 1;
}

/* 0x020CD468 the BGM boards the farm has, a bit for each */
s32 Farm_GetBgmBoards(void *saveFarm)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->bgmBoards;
}

/* 0x020CD480 the farm gets a terrain board; 0 = it has it already or there is no such board */
s32 Farm_AddTerrainBoard(SaveFarm *farm, s32 board)
{
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    if (board < 0 || board >= TERRAIN_COUNT) {
        return 0;
    }
    if (farm->terrainBoards & (1 << board)) {
        return 0;
    }
    farm->terrainBoards |= 1 << board;
    return 1;
}

/* 0x020CD4CC the terrain boards the farm has, a bit for each */
s32 Farm_GetTerrainBoards(void *saveFarm)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->terrainBoards;
}

/* 0x020CD4E4 puts a BGM board to use, 0 = none. Whether the farm has it is not asked. */
void Farm_SetBgmBoard(void *saveFarm, s32 board)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return;
    }
    if (board < 0 || board >= BGM_BOARD_COUNT) {
        return;
    }
    farm->bgmBoard = board;
}

/* 0x020CD50C the BGM board in use, 0 = none */
s32 Farm_GetBgmBoard(void *saveFarm)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->bgmBoard;
}

/* 0x020CD524 how many BGM boards the farm has */
s32 Farm_CountBgmBoards(void *saveFarm)
{
    SaveFarm *farm = saveFarm;
    s32 i;
    s32 count;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    count = 0;
    for (i = 1; i < BGM_BOARD_COUNT; i++) {
        if (farm->bgmBoards & (1 << i)) {
            count++;
        }
    }
    return count;
}

/* 0x020CD560 puts a terrain board to use. Whether the farm has it is not asked. */
void Farm_SetTerrain(void *saveFarm, s32 terrain)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return;
    }
    if (terrain < 0 || terrain >= TERRAIN_COUNT) {
        return;
    }
    farm->terrain = terrain;
}

/* 0x020CD588 the terrain in use, 0 = that of a new farm */
s32 Farm_GetTerrain(void *saveFarm)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->terrain;
}

/* 0x020CD5A0 how many terrain boards the farm has */
s32 Farm_CountTerrainBoards(void *saveFarm)
{
    SaveFarm *farm = saveFarm;
    s32 i;
    s32 count;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    count = 0;
    for (i = 1; i < TERRAIN_COUNT; i++) {
        if (farm->terrainBoards & (1 << i)) {
            count++;
        }
    }
    return count;
}

/* 0x020CD5DC how many Digimon can live on the farm */
s32 Farm_GetMaxMembers(void *saveFarm)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->maxMembers;
}

/* 0x020CD5F4 how many Digimon live on the farm */
s32 Farm_CountMembers(void *saveFarm)
{
    SaveFarm *farm = saveFarm;
    s32 i;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < FARM_MEMBER_PLACES; i++) {
        if (farm->members[i] == 0) {
            break;
        }
    }
    return i;
}

/* 0x020CD630 puts a Digimon on the farm: takes off its equipment and takes it out of the party or off its old farm. 0 = no room */
s32 Farm_AddMember(void *saveFarm, s32 digimonId)
{
    SaveFarm *farm = saveFarm;
    DigimonData *digimon;
    s32 i;
    s32 maxMembers;
    s32 place;

    if (farm == 0 || farm->id == 0 || digimonId == 0) {
        return 0;
    }
    for (i = 0; i < FARM_MEMBER_PLACES && farm->members[i] != 0; i++) {
    }
    if (i == FARM_MEMBER_PLACES) {
        return 0;
    }
    maxMembers = Farm_GetMaxMembers(farm);
    if (i >= maxMembers) {
        return 0;
    }
    digimon = Digimon_FindInList(gSaveData.digimon, digimonId);
    Bag_TakeOffEquip(digimonId, 2);
    Bag_TakeOffEquip(digimonId, 1);
    Bag_TakeOffEquip(digimonId, 0);
    place = Digimon_GetPlace(digimonId);
    switch (place) {
    case DIGIMON_IN_PARTY:
        Party_Remove(digimonId);
        break;
    case DIGIMON_ON_FARM:
        Farm_RemoveMember(digimonId);
        break;
    }
    farm->members[i] = digimonId;
    if (Farm_AddMemberEvents(farm->id, digimonId, FARM_TALK_NEW_MEMBER) != 0) {
        farm->newMember = digimonId;
    }
    digimon->farmEvents &= FARM_TALK_TALKED;
    Digimon_AddFarmEvents(digimonId, FARM_TALK_MOVED_IN);
    Digimon_AddFriendship(digimonId, 0);
    return 1;
}

/* 0x020CD744 takes a Digimon off its farm; the place of the farm, -1 = it was on none (0 without an id) */
s32 Farm_RemoveMember(s32 digimonId)
{
    s32 index;
    SaveFarm *farm;
    s32 i;

    if (digimonId == 0) {
        return 0;
    }
    index = Farm_FindIndexByMember(digimonId, gSaveData.farms);
    if (index == -1) {
        return -1;
    }
    farm = &gSaveData.farms[index];
    for (i = 0; i < FARM_MEMBER_PLACES; i++) {
        if (digimonId == farm->members[i]) {
            break;
        }
    }
    if (i == FARM_MEMBER_PLACES) {
        return -1;
    }
    if (digimonId == farm->newMember) {
        Farm_ClearMemberEvents(farm->id, FARM_TALK_NEW_MEMBER);
        farm->newMember = 0;
    }
    for (; i < FARM_MEMBER_PLACES - 1; i++) {
        farm->members[i] = farm->members[i + 1];
    }
    farm->members[i] = 0;
    return index;
}

/* 0x020CD7FC the farm a Digimon is on, 0 = none */
void *Farm_FindByMember(s32 digimonId)
{
    s32 index = Farm_FindIndexByMember(digimonId, gSaveData.farms);

    if (index < 0 || index > SAVE_FARM_COUNT) {
        return 0;
    }
    return &gSaveData.farms[index];
}

/* 0x020CD834 the same as a place in a list of four farms (the own ones or a friend's), -1 = none */
s32 Farm_FindIndexByMember(s32 digimonId, void *farms)
{
    SaveFarm *farm = farms;
    s32 index;
    s32 i;

    if (digimonId == 0) {
        return -1;
    }
    for (index = 0; index < SAVE_FARM_COUNT; index++, farm++) {
        if (farm->id != 0) {
            for (i = 0; i < FARM_MEMBER_PLACES; i++) {
                if (digimonId == farm->members[i]) {
                    return index;
                }
            }
        }
    }
    return -1;
}

/* 0x020CD894 puts goods on the farm; 0 = they stand on a farm already, or there is no place or no space left */
s32 Farm_AddGoods(void *saveFarm, s32 goodsId)
{
    SaveFarm *farm = saveFarm;
    s32 i;
    s32 maxSpace;
    s32 used;

    if (farm == 0 || farm->id == 0 || goodsId == 0) {
        return 0;
    }
    if (Farm_FindByGoods(goodsId) != 0) {
        return 0;
    }
    for (i = 0; i < FARM_GOODS_PLACES && farm->goods[i] != 0; i++) {
    }
    if (i == FARM_GOODS_PLACES) {
        return 0;
    }
    maxSpace = Farm_GetMaxSpace(farm);
    used = Farm_GetUsedSpace(farm, gSaveData.farmGoods);
    if (used + Goods_GetSpaceById(gSaveData.farmGoods, goodsId) > maxSpace) {
        return 0;
    }
    farm->goods[i] = goodsId;
    if (Farm_AddMemberEvents(farm->id, 0, FARM_TALK_NEW_GOODS) > 0) {
        farm->newGoods = ((SaveItem *)Goods_Find(gSaveData.farmGoods, goodsId))->id;
    }
    Farm_SortGoods(farm);
    return 1;
}

/* 0x020CD978 takes goods off their farm; 0 = they were on none */
s32 Farm_RemoveGoods(s32 goodsId)
{
    s32 i;
    SaveFarm *farm;

    if (goodsId == 0) {
        return 0;
    }
    farm = Farm_FindByGoods(goodsId);
    if (farm == 0) {
        return 0;
    }
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        if (goodsId == farm->goods[i]) {
            break;
        }
    }
    if (goodsId == farm->newGoods) {
        Farm_ClearMemberEvents(farm->id, FARM_TALK_NEW_GOODS);
        farm->newGoods = 0;
    }
    for (; i < FARM_GOODS_PLACES - 1; i++) {
        farm->goods[i] = farm->goods[i + 1];
    }
    farm->goods[i] = 0;
    return 1;
}

/* 0x020CDA0C the farm that goods stand on, 0 = none */
void *Farm_FindByGoods(s32 goodsId)
{
    s32 index;
    s32 i;
    SaveFarm *farm;

    if (goodsId == 0) {
        return 0;
    }
    for (index = 0; index < SAVE_FARM_COUNT; index++) {
        farm = Farm_Get(index);
        if (farm->id != 0) {
            for (i = 0; i < FARM_GOODS_PLACES; i++) {
                if (goodsId == farm->goods[i]) {
                    return farm;
                }
            }
        }
    }
    return 0;
}

/* 0x020CDA6C the space for goods on the farm */
s32 Farm_GetMaxSpace(void *saveFarm)
{
    SaveFarm *farm = saveFarm;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    return farm->maxSpace;
}

/* 0x020CDA84 the space that the farm's goods take. goodsList: SaveData.farmGoods or a friend's */
s32 Farm_GetUsedSpace(void *saveFarm, void *goodsList)
{
    SaveFarm *farm = saveFarm;
    s32 i;
    s32 sum;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    sum = 0;
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        if (farm->goods[i] == 0) {
            break;
        }
        sum += Goods_GetSpaceById(goodsList, farm->goods[i]);
    }
    return sum;
}

/* 0x020CDAD8 how many goods stand on the farm */
s32 Farm_CountGoods(void *saveFarm)
{
    SaveFarm *farm = saveFarm;
    s32 i;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        if (farm->goods[i] == 0) {
            break;
        }
    }
    return i;
}

/* 0x020CDB14 order of the goods on a farm, for the sort: the bigger first, then by id, empty places last */
s32 Goods_Compare(s32 *first, s32 *second)
{
    s32 idA = *first;
    s32 idB = *second;
    SaveItem *goodsA;
    SaveItem *goodsB;
    s32 spaceA;
    s32 spaceB;

    if (idA == 0 && idB == 0) {
        return 0;
    }
    if (idA == 0 && idB != 0) {
        return 1;
    }
    if (idA != 0 && idB == 0) {
        return -1;
    }
    goodsA = Goods_Find(gSaveData.farmGoods, idA);
    goodsB = Goods_Find(gSaveData.farmGoods, idB);
    spaceA = Goods_GetSpace(goodsA->kind);
    spaceB = Goods_GetSpace(goodsB->kind);
    if (spaceA < spaceB) {
        return 1;
    }
    if (spaceA > spaceB) {
        return -1;
    }
    if ((u32)goodsA->id > (u32)goodsB->id) {
        return 1;
    }
    return -((u32)goodsA->id < (u32)goodsB->id);
}

/* The SDK's integer logarithm, used by its macro for the work space of its sort */
static inline s32 ilog2(s32 x)
{
    s32 r;

    asm { clz x, x }
    r = 31 - x;
    return r;
}

/* 0x020CDBC8 sorts the goods of the farm by Goods_Compare */
void Farm_SortGoods(SaveFarm *farm)
{
    s32 count = FARM_GOODS_PLACES;
    s32 workSize;

    if (ilog2(count) <= 0) {
        workSize = 4;
    } else {
        workSize = (ilog2(count) + 1) * 4 * 2;
    }
    MATH_QSort(farm->goods, FARM_GOODS_PLACES, sizeof(farm->goods[0]), Goods_Compare, Video_AllocForFrame(workSize));
}

/* 0x020CDC34 a Digimon by its id in a list of MAX_DIGIMON records (SaveData.digimon or a friend's), 0 = not there */
void *Digimon_FindInList(void *digimonList, s32 id)
{
    s32 i;
    DigimonData *list = digimonList;

    if (list == 0) {
        return 0;
    }
    for (i = 0; i < MAX_DIGIMON; i++) {
        if (list[i].id != 0 && id == list[i].id) {
            return &list[i];
        }
    }
    return 0;
}

/* 0x020CDC7C is a friend's Digimon on the farm for Wireless Training? */
s32 Farm_HasGuest(SaveFarm *farm)
{
    s32 i;

    if (farm == 0) {
        return 0;
    }
    for (i = 0; i < FARM_MEMBER_PLACES; i++) {
        s32 member = farm->members[i];

        if (member == 0) {
            break;
        }
        if (Digimon_GetFlagsById(member) & DIGIMON_GUEST) {
            return 1;
        }
    }
    return 0;
}

/* 0x020CDCC4 is there any Digimon on any farm? DigiEggs out of Matching do not count. */
s32 Farm_HasAnyDigimon(void)
{
    s32 found;
    s32 i;
    DigimonData *digimon;

    if (Farm_Count() <= 0) {
        return 0;
    }
    found = 0;
    digimon = gSaveData.digimon;
    for (i = 0; i < MAX_DIGIMON; i++, digimon++) {
        if (digimon->id != 0 && Farm_FindByMember(digimon->id) != 0
            && (Digimon_GetFlags(digimon) & DIGIMON_MATCHING_EGG) == 0) {
            found = 1;
            break;
        }
    }
    return found;
}

/* 0x020CDD2C is there a friend's Digimon here or an own one at a friend's, for Wireless Training? */
s32 Digimon_IsAnyInTraining(void)
{
    s32 i;
    u8 found = 0;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (gSaveData.digimon[i].id != 0) {
            if ((Digimon_GetFlags(&gSaveData.digimon[i]) & DIGIMON_GUEST) != 0) {
                found |= 1;
            }
            if ((Digimon_GetFlags(&gSaveData.digimon[i]) & DIGIMON_AWAY) != 0) {
                found |= 2;
            }
        }
    }
    return found != 0;
}

/* 0x020CDDA0 goods by their id in a list of SAVE_GOODS_COUNT records (SaveData.farmGoods or a friend's), 0 = not there */
void *Goods_Find(void *goodsList, s32 id)
{
    SaveItem *list = goodsList;
    s32 i;

    for (i = 0; i < SAVE_GOODS_COUNT; i++) {
        if (id == list[i].id) {
            return &list[i];
        }
    }
    return 0;
}

/* 0x020CDDD4 the space that goods take, by their id */
s32 Goods_GetSpaceById(void *goodsList, s32 id)
{
    SaveItem *goods = Goods_Find(goodsList, id);

    if (id == 0) {
        return 0;
    }
    if (goods->id == 0) {
        return 0;
    }
    return Goods_GetSpace(goods->kind);
}

/* 0x020CDE08 row of gGoodsNames, by their id; -1 = none */
s32 Goods_GetNameNumberById(void *goodsList, s32 id)
{
    SaveItem *goods = Goods_Find(goodsList, id);

    if (id == 0) {
        return -1;
    }
    if (goods->id == 0) {
        return -1;
    }
    return Goods_GetNameNumber(goods->kind);
}

/* 0x020CDE3C the player gets new goods; their id, 0 = there are SAVE_GOODS_COUNT already */
s32 Goods_Add(u16 kind)
{
    s32 i;
    SaveItem *goods;

    for (i = 0; i < SAVE_GOODS_COUNT; i++) {
        if (gSaveData.farmGoods[i].id == 0) {
            break;
        }
    }
    if (i == SAVE_GOODS_COUNT) {
        return 0;
    }
    goods = &gSaveData.farmGoods[i];
    gSaveData.farmGoods[i].id = SaveData_NextId();
    goods->kind = kind;
    return gSaveData.farmGoods[i].id;
}

/* 0x020CDEA4 takes goods off their farm and away from the player; 0 = there are none with this id */
s32 Goods_Remove(s32 id)
{
    s32 i;

    Farm_RemoveGoods(id);
    for (i = 0; i < SAVE_GOODS_COUNT; i++) {
        if (id == gSaveData.farmGoods[i].id) {
            break;
        }
    }
    if (i == SAVE_GOODS_COUNT) {
        return 0;
    }
    for (; i < SAVE_GOODS_COUNT - 1; i++) {
        gSaveData.farmGoods[i] = gSaveData.farmGoods[i + 1];
    }
    gSaveData.farmGoods[i].id = 0;
    return 1;
}

/* 0x020CDF4C the food the farm gives in a day: that of its goods, and while a training runs once more what goods with food brought as a
 * training success (SaveData.farmActions) */
s32 Farm_GetFood(void *saveFarm, void *goodsList)
{
    SaveFarm *farm = saveFarm;
    s32 sum;
    s32 i;
    FarmEffect *effect;
    FarmAction *action;

    sum = 0;
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < FARM_GOODS_PLACES && farm->goods[i] != 0; i++) {
        effect = Goods_GetEffect(((SaveItem *)Goods_Find(goodsList, farm->goods[i]))->kind);
        if (Effect_GetGroup(effect->kind) == EFFECT_GROUP_FOOD) {
            sum += effect->success;
        }
    }
    if (Flag_Test(FLAG_FARM_TRAINING_RUNS) != 0) {
        for (i = 0; i < FARM_ACTION_COUNT; i++) {
            action = FarmActions_Get(i);
            if (action == 0) {
                break;
            }
            if (farm == Farm_Get(action->farm)) {
                effect = Goods_GetEffect(action->goodsKind);
                if (Effect_GetGroup(effect->kind) == EFFECT_GROUP_FOOD) {
                    if (action->result == TRAINING_SUCCESS) {
                        sum += effect->success;
                    } else if (action->result == TRAINING_GREAT_SUCCESS) {
                        sum += effect->greatSuccess;
                    }
                }
            }
        }
    }
    return sum;
}

/* 0x020CE040 the food the farm's members need in a day: numbers of Digimon and needs per group, returns the sum. Digimon that are away
 * and DigiEggs need none. */
s32 Farm_GetFoodNeed(void *saveFarm, void *digimonList, s32 *counts, s32 *needs)
{
    SaveFarm *farm = saveFarm;
    FoodGroupMap groups = sFoodGroups;
    FoodNeeds food = sFoodNeeds;
    s32 i;
    s32 sum;
    DigimonData *member;
    s32 k;

    for (i = 0; i < FOOD_GROUPS; i++) {
        counts[i] = 0;
        needs[i] = 0;
    }
    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (k = 0; k < FARM_MEMBER_PLACES && farm->members[k] != 0; k++) {
        member = Digimon_FindInList(digimonList, farm->members[k]);
        if ((Digimon_GetFlags(member) & (DIGIMON_AWAY | DIGIMON_MATCHING_EGG)) == 0) {
            counts[groups.group[member->stage]]++;
        }
    }
    sum = 0;
    for (i = 0; i < FOOD_GROUPS; i++) {
        needs[i] = food.perDigimon[i] * counts[i];
        sum += needs[i];
    }
    return sum;
}

/* 0x020CE180 how fast the members grow, in percent by FAMILY_..., and the mean: 100, the BGM board's part, -20 to 30 for the food; 40
 * percent more with a friend's Digimon */
s32 Farm_GetGrowthRates(void *farm, void *digimonList, void *goodsList, void *rates)
{
    s32 *out = rates;
    s32 counts[FOOD_GROUPS];
    s32 needs[FOOD_GROUPS];
    s8 *boardBonuses;
    s32 food;
    s32 need;
    float ratio;
    s32 foodBonus;
    s32 hasGuest;
    s32 i;
    s32 sum;

    boardBonuses = BgmBoard_GetBonuses(Farm_GetBgmBoard(farm));
    food = Farm_GetFood(farm, goodsList);
    need = Farm_GetFoodNeed(farm, digimonList, counts, needs);
    if (need <= 0 || food == need) {
        ratio = 1.0f;
    } else {
        ratio = (float)food / (float)need;
    }
    if (ratio > 2.0f) {
        foodBonus = 30;
    } else if (ratio > 1.5f) {
        foodBonus = 20;
    } else if (ratio > 1.0f) {
        foodBonus = 10;
    } else if (1.0f == ratio) {
        foodBonus = 0;
    } else if (ratio > 0.5f) {
        foodBonus = -10;
    } else {
        foodBonus = -20;
    }
    hasGuest = Farm_HasGuest(farm);
    sum = 0;
    for (i = 0; i < 8; i++) {
        out[i] = foodBonus + (boardBonuses[i] + 100);
        if (hasGuest != 0) {
            out[i] = out[i] * 140 / 100;
        }
        sum += out[i];
    }
    return sum / 8;
}

/* 0x020CE2E0 how well the farm is fed: 0 (more than twice the need), 3 (just the need) to 5 (half or less), -1 = nobody eats */
s32 Farm_GetFoodLevel(void *farm, void *digimonList, void *goodsList)
{
    s32 counts[FOOD_GROUPS];
    s32 needs[FOOD_GROUPS];
    s32 need;
    s32 food;
    float ratio;

    need = Farm_GetFoodNeed(farm, digimonList, counts, needs);
    if (need == 0) {
        return -1;
    }
    food = Farm_GetFood(farm, goodsList);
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

/* 0x020CE3C0 the experience of a round of training by FAMILY_...: the terrain's and the goods', and the sum */
s32 Farm_GetExp(void *saveFarm, void *goodsList, void *exp)
{
    SaveFarm *farm = saveFarm;
    s32 *out = exp;
    s32 i;
    s32 family;
    s32 k;
    s32 sum;
    SaveItem *goods;
    FarmEffect *effect;

    if (farm == 0 || farm->id == 0) {
        return 0;
    }
    for (i = 0; i < 8; i++) {
        out[i] = Terrain_GetExp(farm->terrain, i);
    }
    for (i = 0; i < FARM_GOODS_PLACES; i++) {
        if (farm->goods[i] == 0) {
            break;
        }
        goods = Goods_Find(goodsList, farm->goods[i]);
        if (goods == 0 || goods->id == 0) {
            break;
        }
        effect = Goods_GetEffect(goods->kind);
        if (effect == 0) {
            break;
        }
        switch (effect->kind) {
        case EFFECT_EXP_HOLY:
            out[FAMILY_HOLY] += effect->success;
            break;
        case EFFECT_EXP_DARK:
            out[FAMILY_DARK] += effect->success;
            break;
        case EFFECT_EXP_DRAGON:
            out[FAMILY_DRAGON] += effect->success;
            break;
        case EFFECT_EXP_BEAST:
            out[FAMILY_BEAST] += effect->success;
            break;
        case EFFECT_EXP_BIRD:
            out[FAMILY_BIRD] += effect->success;
            break;
        case EFFECT_EXP_MACHINE:
            out[FAMILY_MACHINE] += effect->success;
            break;
        case EFFECT_EXP_AQUAN:
            out[FAMILY_AQUAN] += effect->success;
            break;
        case EFFECT_EXP_INSECT_PLANT:
            out[FAMILY_INSECT_PLANT] += effect->success;
            break;
        case EFFECT_EXP_ALL:
            for (family = 0; family < 8; family++) {
                out[family] += effect->success;
            }
            break;
        }
    }
    sum = 0;
    for (k = 0; k < 8; k++) {
        sum += out[k];
    }
    return sum;
}

/* 0x020CE564 does the farm give the food that its members need? */
s32 Farm_HasEnoughFood(s32 index)
{
    s32 counts[FOOD_GROUPS];
    s32 needs[FOOD_GROUPS];
    SaveFarm *farm;
    s32 food;

    farm = Farm_Get(index);
    if (farm == 0) {
        return 1;
    }
    food = Farm_GetFood(farm, gSaveData.farmGoods);
    return Farm_GetFoodNeed(farm, gSaveData.digimon, counts, needs) <= food;
}

/* 0x020CE5BC one round of training: the members of all farms get experience, then all Digimon that are here gain their levels. before
 * gets a copy of the Digimon as they were, if it is not 0. After three rounds in which nobody talked to a Digimon its friendship
 * rises by 2. */
void Farm_TrainAll(void *before)
{
    s32 exp[8];
    s32 rates[8];
    s32 gains[8];
    s32 farmCount;
    s32 i;
    s32 family;
    SaveFarm *farm;
    s32 k;
    DigimonData *member;
    s32 memberCount;
    DigimonData *digimon;
    s32 levels;
    s32 oldLevel;

    if (before != 0) {
        MI_CpuCopy8(gSaveData.digimon, before, sizeof(gSaveData.digimon));
    }
    farmCount = Farm_Count();
    for (i = 0; i < farmCount; i++) {
        farm = Farm_Get(i);
        memberCount = Farm_CountMembers(farm);
        Farm_GetGrowthRates(farm, gSaveData.digimon, gSaveData.farmGoods, rates);
        Farm_GetExp(farm, gSaveData.farmGoods, exp);
        for (k = 0; k < memberCount; k++) {
            if (farm->members[k] == 0) {
                break;
            }
            member = Digimon_Find(farm->members[k]);
            if (member != 0 && member->family < FAMILY_UNKNOWN) {
                for (family = 0; family < 8; family++) {
                    Digimon_AddFarmExp(family, member, exp[family] * rates[member->family] / 100);
                }
            }
        }
    }
    digimon = gSaveData.digimon;
    for (i = 0; i < MAX_DIGIMON; i++, digimon++) {
        if (digimon->id != 0 && (Digimon_GetFlags(digimon) & DIGIMON_AWAY) == 0) {
            oldLevel = digimon->level;
            for (family = 0; family < 8; family++) {
                gains[family] = digimon->farmExp[family];
            }
            levels = Digimon_GainExp(digimon, gains);
            digimon->level += levels;
            if (levels > 0) {
                LevelUp_AddTamerPoints(oldLevel, digimon->level);
            }
            if (digimon->farmEvents & FARM_TALK_ANY_TALKED) {
                Digimon_ClearFarmEvents(digimon->id, FARM_TALK_SILENT_ROUNDS);
            } else {
                digimon->farmEvents += FARM_TALK_SILENT_ROUND;
                if ((digimon->farmEvents & FARM_TALK_SILENT_ROUNDS) == FARM_TALK_SILENT_ROUNDS) {
                    Digimon_ChangeValue(VALUE_FRIENDSHIP, digimon, 2, -1, 0, 0);
                    Digimon_ClearFarmEvents(digimon->id, FARM_TALK_SILENT_ROUNDS);
                }
            }
            Digimon_ClearFarmEvents(digimon->id, FARM_TALK_ANY_TALKED);
            digimon->stress = 0;
            for (family = 0; family < 8; family++) {
                digimon->farmExp[family] = 0;
            }
        }
    }
    Record_UpdateLevel();
}

/* 0x020CE7EC row of the table of places: a PlaceData (script_commands.c) for the map with this number, valid for one frame */
void *Place_GetData(u16 map)
{
    u8 (*table)[8] = Video_AllocForFrame(0x868);

    File_Read("/dat/ec/enctbl.bin", table);
    return table[map];
}

/* 0x020CE81C the random enemies of a map: an EncounterTable, read from its file if it is not the one in memory */
s16 *Encounter_GetTable(u16 map)
{
    char name[0x14];
    char path[0x40];

    if (map != gEncounterFileId) {
        OS_SPrintf(name, "e%03d.bin", map);
        String_Join(path, "/dat/ec/", name);
        File_Read(path, &gEncounterTable);
        gEncounterFileId = map;
    }
    return &gEncounterTable.count;
}

/* 0x020CE888 a table of drops: eight pairs of a thing (negative = money) and its share of 200, 32 bytes. A file holds twenty of them.
 * An error of the original: it is not read again for the same number only, although the others of that file are there too. */
void *Encounter_GetDrops(u16 dropTable)
{
    char name[0x14];
    char path[0x40];

    if (dropTable != gDropTableId) {
        OS_SPrintf(name, "i%03d.bin", dropTable / 20);
        String_Join(path, "/dat/ec/", name);
        File_Read(path, gEncounterDropFile);
        gDropTableId = dropTable;
    }
    return gEncounterDropFile + (dropTable % 20) * 32;
}

/* 0x020CE924 how many enemies the next random battle shall have */
s32 Encounter_GetWantedCount(void)
{
    ScriptTask *task = Script_GetTask();

    return task->enemyCount;
}
