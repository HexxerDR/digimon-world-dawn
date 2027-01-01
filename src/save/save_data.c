/* arm9 0x0202E748-0x02034438, 161 functions: the save data and the records of the game. Compiler flags: -ipa file -str noreuse
 * What a new game starts with, flags, the Digimon of the player and their digivolutions, party, gallery, counters, play time,
 * and the access to the data files of species, enemies, equipment and digivolutions. Screen_SetMode stands among them.
 * The save data is one object, gSaveData (0x7B2C bytes): the ROM reaches its fields from the start of this file's .bss.
 * The records are described in save_data.h (DigimonData, SaveData), digimon_tables.h (items, moves, traits) and below
 * (Species, EvoData). */
#include "types.h"
#include "nitro_hwreg.h"
#include "shared/battle.h"
#include "shared/common.h"
#include "shared/digimon.h"
#include "shared/digimon_tables.h"
#include "shared/engine.h"
#include "shared/farm.h"
#include "shared/graphics.h"
#include "shared/loading.h"
#include "shared/menu.h"
#include "shared/nitro_sdk.h"
#include "shared/quest.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"
#include "shared/save_data.h"
#include "shared/sound.h"
#include "shared/sprites.h"
#include "shared/text.h"
#include "shared/windows.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* Places in the lists of DigimonData and Species */
enum {
    FAMILY_COUNT = 9,           /* with FAMILY_UNKNOWN */
    FARM_FAMILY_COUNT = 8,      /* DigimonData.farmExp has no place for FAMILY_UNKNOWN */
    ELEMENT_COUNT = 8,
    PERSONALITY_COUNT = 8,
    LEARN_MOVES = 4,            /* Species.learnMoves; these places of DigimonData.moves stay in a digivolution */
    STAGE_PLACES = 5,           /* EvoLine.species */
    EQUIP_ICON_ANY_FAMILY = 9   /* last place of gEquipFamilyIcons */
};

/* Species.stage and DigimonData.stage beside STAGE_: no species of this game has it, the code takes it as Ultimate. As index into
 * gStageIconAnims it stands for numbers that are no Digimon. */
enum {
    STAGE_UNUSED = 5
};

/* The species are sorted by stage */
enum {
    IN_TRAINING_FIRST = 0x41,
    IN_TRAINING_END = 0x60,
    ROOKIE_FIRST = 0x61,
    ROOKIE_END = 0xa7,
    CHAMPION_FIRST = 0xa8,
    CHAMPION_END = 0x11f,
    ULTIMATE_FIRST = 0x120,
    ULTIMATE_END = 0x190,
    MEGA_FIRST = 0x191,
    MEGA_END = 0x1f5,
    FAMILY_KNOWN_END = 0x309,   /* Species_GetFamily: -1 from here on */
    SPECIES_LINK_COUNT = 932    /* rows of gSpeciesLinks */
};

/* EvoLine.stages: the stages above the one it starts with */
enum {
    OPEN_FROM_CHAMPION = 0x1c,
    OPEN_FROM_ULTIMATE = 0x18,
    OPEN_FROM_MEGA = 0x10
};

/* EvoData: how many forms a species can change into, and how many conditions each change has */
enum {
    NEXT_FORMS = 3,
    CONDITIONS = 3
};

/* The files /dat/dm, en, eq and sk */
enum {
    RECORDS_PER_FILE = 8,
    NO_LOADED_FILE = 0xffff
};

/* Highest values of the counters */
enum {
    MAX_COUNTER = 999,
    MAX_DEFEATED_SUM = 99999,
    MAX_DAMAGE_RECORD = 9999,
    MAX_MONEY = 999999,
    MAX_TAMER_POINTS = 999999,
    MAX_HOURS = 999,
    MAX_PLAY_TIME = MAX_HOURS * PLAY_TIME_HOUR + 59 * PLAY_TIME_MINUTE + 59 * PLAY_TIME_SECOND,
    SCAN_DATA_FULL = 100        /* percent; from here on the species can be made in the DigiLab */
};

/* Ranges of flags that Flag_Set and its neighbours treat in their own way */
enum {
    FLAG_WITH_SOUND_FIRST = 0x296,      /* the player hears it when one of these is new */
    FLAG_WITH_SOUND_LAST = 0x5b5,
    DESTINATIONS = 21,                  /* on the map of destinations, FLAG_DESTINATION_OPEN and FLAG_DESTINATION_STAYS */
    FLAG_NEVER = 0xc3e,                 /* Flag_Test never says yes to it */
    FLAG_TEMPORARY_FIRST_END = 0x45,    /* 0 to this one, and the next range, hold only on one map */
    FLAG_TEMPORARY_SECOND = 0xc1c,
    FLAG_TEMPORARY_SECOND_COUNT = 100
};

enum {
    SOUND_NEW_FLAG = 0xb5,
    NO_SAVED_MAP = 0xffff,              /* SaveInfo.map: there is no save */
    FIRST_MAP_WITH_PLACE = 0xec,        /* the map of gMapPlaceNames[0] */
    ID_EXTRA_DIGIMON = -2,              /* Digimon_Find: a record of overlay 6 */
    WIRELESS_TEXT_OWNER = 0x57,         /* the name that Lineage_ReplaceNames gives to the ancestors' owners */
    WIRELESS_WINS = 2,                  /* places of SaveData.wirelessRecord */
    WIRELESS_LOSSES = 3,
    NAME_BYTES_END = 0xff,              /* end of a name in bytes; in halfwords it is LETTER_END */
    FARM_TALKS_AGAIN = 0x1780           /* FARM_TALK_ bits that go with every round: gift, quiz, question, talked, used */
};

/* Screen_SetMode: names of the SDK for the graphics modes, and all five layers at once */
enum {
    GX_DISPMODE_GRAPHICS = 1,
    GX_BGMODE_0 = 0,                    /* four backgrounds of tiles */
    GX_BGMODE_3 = 3,                    /* background 3 can be rotated */
    GX_BG0_AS_2D = 0,
    VIDEO_ALL_LAYERS = 0x1f
};

/* TimerTask.state */
enum {
    TIMER_START = 0,
    TIMER_COUNTING = 500,
    TIMER_WAITING = 600         /* until PlayTime_StartCounting */
};

/* ---- types ---- */

/* The Digimon of the player: DigimonData with EvoLine, LinkName and Lineage, save_data.h */

/* Task of PlayTime_Task, the play time counter */
typedef struct TimerTask {
    u8 head[0x1c];
    s16 state;          /* 0x1c: TIMER_... */
    s16 unused;
} TimerTask;

/* ---- the functions of this file ---- */

s32 SaveData_MakePlayerId(void);
void Screen_SetMainOnTop(s16 onTop);
void Sprite_SetMappingMain(u32 mapping);
void Sprite_SetMappingSub(u32 mapping);
void Background_SetScreenBase(s32 base);
void Background_SetCharBase(s32 base);
void Background_SetupSub3(s16 size, s16 colors256, s16 map, s16 tiles);
void Background_SetupSub2(s16 size, s16 colors256, s16 map, s16 tiles);
void Background_SetupSub1(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot);
void Background_SetupSub0(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot);
void Background_SetupMain3(s16 size, s16 colors256, s16 map, s16 tiles);
void Background_SetupMain1(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot);
void Background_SetupMain2(s16 size, s16 colors256, s16 map, s16 tiles);
void Background_SetupMain0(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot);
void Background_SetupExtendedSub3(s16 size, s16 wrap, s16 map, s16 tiles);
void Background_SetupExtendedMain3(s16 size, s16 wrap, s16 map, s16 tiles);
void Digimon_SetName(s32 id, u16 *name);
s32 Species_GetIconStage(s32 species);
void SaveData_ClearDigimon(SaveData *save);
void SaveData_ClearBag(SaveData *save);
u8 Personality_Choose(u32 mask);
void Party_Clear(void);
u8 EvoCond_Check(DigimonData *digimon, EvoCond *cond);
s32 Party_FindFree(void);
s32 TrainingRound_Set(s16 round);
void Digimon_Heal(s32 id);
void Record_UpdateOwned(void);
void PlayTime_Task(void);
void PlayTime_Set(s32 hours, s32 minutes, s32 seconds);
void Digimon_InitLineage(DigimonData *digimon);
void Lineage_Init(Lineage *lineage);
void Name_ToBytes(u8 *dst, u16 *src);

/* ---- tables ---- */

/* 0x02100F08 animation of the picture 0x93 by the result of Species_GetIconStage */
const s16 gStageIconAnims[6] = { 18, 19, 20, 21, 22, 17 };
/* 0x02100F14 picture by element, for Element_CreateIconMain and ..Sub */
const u16 gElementIcons[8] = { 166, 167, 161, 168, 163, 165, 164, 162 };
/* 0x02100F24 animation of the picture 0x93 by family */
const s16 gFamilyIconAnims[9] = { 0, 1, 2, 3, 4, 5, 6, 7, 8 };
/* 0x02100F36 picture by family, for equipment that only one family can wear; the last is for every number above */
const u16 gEquipFamilyIcons[10] = { 468, 473, 469, 475, 474, 470, 472, 471, 476, 476 };
/* 0x02100F4C number of the place name by map, 0xec to 0x1f4 */
const u8 gMapPlaceNames[0x109] = {
    0, 21, 22, 23, 27, 25, 26, 24, 28, 28, 29, 29, 30, 30, 31, 31,
    32, 33, 33, 34, 35, 35, 36, 37, 38, 39, 43, 41, 42, 40, 28, 28,
    29, 29, 44, 44, 45, 45, 46, 47, 47, 48, 49, 49, 50, 51, 51, 52,
    53, 54, 55, 56, 57, 58, 59, 60, 61, 62, 63, 64, 65, 66, 67, 68,
    69, 70, 71, 72, 73, 74, 3, 3, 3, 3, 3, 3, 3, 3, 7, 7,
    7, 7, 7, 7, 7, 7, 7, 4, 4, 4, 4, 4, 4, 4, 4, 10,
    10, 10, 10, 10, 10, 10, 10, 9, 9, 9, 9, 9, 9, 9, 9, 8,
    8, 8, 8, 8, 8, 8, 8, 8, 8, 8, 13, 13, 13, 13, 13, 13,
    13, 13, 13, 12, 12, 12, 12, 12, 12, 12, 12, 12, 12, 11, 11, 11,
    11, 11, 11, 11, 11, 11, 11, 11, 14, 14, 14, 14, 14, 14, 14, 14,
    14, 14, 14, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 17, 18,
    18, 18, 18, 18, 18, 18, 15, 15, 15, 15, 15, 15, 15, 15, 15, 15,
    15, 15, 15, 16, 16, 16, 16, 16, 16, 16, 16, 16, 16, 19, 19, 19,
    19, 19, 19, 19, 19, 19, 19, 19, 19, 19, 5, 5, 5, 5, 5, 5,
    5, 5, 5, 5, 5, 5, 5, 5, 20, 20, 20, 20, 20, 20, 20, 20,
    20, 20, 20, 20, 20, 20, 20, 20, 20, 6, 6, 6, 6, 6, 6, 6,
    6, 6, 6, 6, 6, 6, 6, 6, 6,
};

/* ---- variables ---- */

/* 0x021357C8 the save data */
SaveData gSaveData;

/* The four files that were read last. Each starts with the distances of its eight records, then come the records. */
/* 0x02135424 /dat/sk/: EvoData */
s32 gEvolutionFile[233];
/* 0x021350A0 /dat/en/: enemies */
s32 gEnemyFile[225];
/* 0x02134E3C /dat/eq/: equipment */
s32 gEquipFile[153];
/* 0x02134BF8 /dat/dm/: Species */
s32 gSpeciesFile[145];

/* 0x02134BF0 what the load screen shows of a save */
SaveInfo gSaveInfo;
/* 0x02134BEC task of PlayTime_Task, 0 = none */
s32 gPlayTimeTaskId;

/* The number of the file in each of the buffers, NO_LOADED_FILE = none; those of the drops and encounters belong to the functions
 * 0x020CE81C and 0x020CE888 */
/* 0x02134BE6 */
u16 gEquipFileId;
/* 0x02134BE2 */
u16 gEvolutionFileId;
/* 0x02134BE0 */
u16 gDropTableId;
/* 0x02134BE4 */
u16 gEncounterFileId;
/* 0x02134BEA */
u16 gSpeciesFileId;
/* 0x02134BE8 */
u16 gEnemyFileId;

/* ---- a new game ---- */

/* 0x0202E748 forgets the loaded data files and makes the save data of a new game. */
void SaveData_Start(void)
{
    gEncounterFileId = NO_LOADED_FILE;
    gSpeciesFileId = NO_LOADED_FILE;
    gEnemyFileId = NO_LOADED_FILE;
    gEquipFileId = NO_LOADED_FILE;
    gDropTableId = NO_LOADED_FILE;
    gEvolutionFileId = NO_LOADED_FILE;
    SaveData_Init(&gSaveData);
    PlayTime_Set(0, 0, 0);
    TrainingRound_Set(1);
    FriendRoster_Reset(gSaveData.friendRoster);
}

/* This one and the next stand in a table of the scripts (0x0211DA7C): its caller 0x0203F360 hands them the script thread, which neither
 * reads. */

/* 0x0202E7A8 */
void Script_DoNothing(void *thread)
{
}

/* 0x0202E7AC puts every Digimon back into its Rookie form (0x020CC230 with 2) with the first values of it, but keeps the name.
 * Species 0x9c stays as it is; why is not known. */
void Digimon_DegenerateAll(void *thread)
{
    u16 name[10];
    s32 species;
    DigimonData *digimon;
    s32 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        digimon = Digimon_GetByIndex(i);

        if (digimon->id == 0 || digimon->species == 0x9c) {
            continue;
        }
        species = Species_GetFormAtStage(digimon->species, 2);
        Text_Copy((u16 *)digimon->name, name);
        Digimon_Init(species, digimon);
        digimon->moves[1] = NO_MOVE;
        digimon->moves[2] = NO_MOVE;
        digimon->moves[3] = NO_MOVE;
        digimon->expToNextLevel = Digimon_GetLevelExpById(digimon->id, digimon->level);
        Digimon_SetName(digimon->id, name);
        Species_SetOwned(species);
        Digimon_InitLineage(digimon);
        Record_UpdateOwned();
    }
}

/* 0x0202E85C gives a Digimon just the experience it needs until it has the level. */
void Digimon_RaiseToLevel(DigimonData *digimon, s32 level)
{
    s32 exp[FAMILY_COUNT];
    s32 i;

    for (i = 0; i < FAMILY_COUNT; i++) {
        exp[i] = 0;
    }
    while (digimon->level < level) {
        exp[0] = Digimon_GetLevelExp(digimon, digimon->level);
        digimon->level += Digimon_GainExp(digimon, exp);
    }
    digimon->exp[0] = 0;
}

/* 0x0202E8D8 clears the save and gives it the values of a new game: 100 money, no Digimon, empty bag. */
void SaveData_Init(SaveData *save)
{
    memset(save, 0, sizeof(SaveData));
    SaveData_SetId(save, "DSDIG2");
    save->version = 1000;
    save->lastId = save->playerId = SaveData_MakePlayerId();
    save->name[0] = 0;
    save->name[1] = -1;
    save->money = 100;
    save->unusedA = 0;
    save->tamerRank = TAMER_NORMAL;
    Party_Clear();
    SaveData_ClearDigimon(save);
    SaveData_ClearBag(save);
    Farm_ClearAll();
    save->questClientId = 0;
    Quest_SetRunning(NO_QUEST);
    MIi_CpuClear32(0, &gSaveInfo, sizeof(gSaveInfo));
    gSaveInfo.map = NO_SAVED_MAP;
    Flag_ClearTemporary();
    Flag_Set(FLAG_CITY_PLAZA_OPEN);
    WayBlocks_InitNewGame();
    NewMoves_Clear();
}

/* 0x0202E9AC a random number that tells this player from others. */
s32 SaveData_MakePlayerId(void)
{
    s32 a = Random_Below(0xffff);
    s32 b = Random_Below(0xffff);

    return a * b;
}

/* 0x0202E9D0 the next number for a Digimon, a farm or a thing; never 0 and nothing from 0xffff0000 on. */
u32 SaveData_NextId(void)
{
    u32 id = gSaveData.lastId;

    do {
        id++;
    } while (id == 0 || id >= 0xffff0000);
    gSaveData.lastId = id;
    return id;
}

/* ---- flags ---- */

/* 0x0202EA00 sets a flag of the save. Two ranges of flags, one behind the other, are those of the destinations: they stay as they are
 * once the same place in the ranges of FLAG_DESTINATION_STAYS is set. */
void Flag_Set(s32 flag)
{
    if (flag >= FLAG_WITH_SOUND_FIRST && flag <= FLAG_WITH_SOUND_LAST && Flag_Test(flag) == 0) {
        Sound_PlayEffect(SOUND_NEW_FLAG);
    }
    if ((flag >= FLAG_DESTINATION_OPEN && flag <= FLAG_DESTINATION_OPEN + DESTINATIONS - 1)
            || (flag >= FLAG_DESTINATION_OPEN + DESTINATIONS && flag <= FLAG_DESTINATION_OPEN + 2 * DESTINATIONS - 1)) {
        if (Flag_Test(flag + (FLAG_DESTINATION_STAYS - FLAG_DESTINATION_OPEN)) != 0) {
            return;
        }
    }
    Bits_Set(flag, gSaveData.flags);
}

/* 0x0202EA98 clears a flag of the save, with the same exception. */
void Flag_Clear(s32 flag)
{
    if ((flag >= FLAG_DESTINATION_OPEN && flag <= FLAG_DESTINATION_OPEN + DESTINATIONS - 1)
            || (flag >= FLAG_DESTINATION_OPEN + DESTINATIONS && flag <= FLAG_DESTINATION_OPEN + 2 * DESTINATIONS - 1)) {
        if (Flag_Test(flag + (FLAG_DESTINATION_STAYS - FLAG_DESTINATION_OPEN)) != 0) {
            return;
        }
    }
    Bits_Clear(flag, gSaveData.flags);
}

/* 0x0202EAFC tests a flag of the save. True for numbers that no flag has, never true for FLAG_NEVER. */
s32 Flag_Test(s32 flag)
{
    if (flag < 0 || flag >= FLAG_COUNT) {
        return 1;
    }
    switch (flag) {
    case FLAG_NEVER:
        return 0;
    default:
        return Bits_Test(flag, gSaveData.flags);
    }
}

/* 0x0202EB48 clears the flags that only hold on one map. Called for a new game, after loading and by the field task when the scene
 * changes. */
void Flag_ClearTemporary(void)
{
    s32 flag;

    for (flag = 0; flag <= FLAG_TEMPORARY_FIRST_END; flag++) {
        Flag_Clear(flag);
    }
    for (flag = FLAG_TEMPORARY_SECOND; flag <= FLAG_TEMPORARY_SECOND + FLAG_TEMPORARY_SECOND_COUNT - 1; flag++) {
        Flag_Clear(flag);
    }
}

/* ---- display modes ---- */

/* 0x0202EB88 sets up one or both screens for a kind of scene: video banks, display mode, order and places of the backgrounds. The
 * modes 1, 3, 4 and 17 touch only the main screen, 2, 5 and 12 only the sub screen; there is no mode 6. */
void Screen_SetMode(s32 mode)
{
    switch (mode) {
    case 0:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        Screen_SetMainOnTop(0);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub3(0, 0, 0, 1);
        Background_SetupSub2(2, 0, 2, 4);
        Background_SetupSub1(2, 0, 4, 5, 0);
        Background_SetupSub0(1, 0, 6, 6, 0);
        Background_SetupMain3(1, 0, 0, 1);
        Background_SetupMain1(1, 0, 4, 6, 0);
        Background_SetupMain2(1, 0, 2, 3);
        Background_SetupMain0(1, 0, 6, 4, 0);
        break;
    case 1:
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 1, 3, 2);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        Background_SetupMain2(1, 0, 0, 1);
        Background_SetupMain3(1, 0, 2, 3);
        Background_SetupMain1(1, 0, 4, 4, 0);
        Background_SetupMain0(1, 0, 6, 5, 0);
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        break;
    case 2:
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesSub(0, 1, 3, 2);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub2(1, 0, 0, 1);
        Background_SetupSub3(1, 0, 2, 3);
        Background_SetupSub1(1, 0, 4, 4, 0);
        Background_SetupSub0(1, 0, 6, 5, 0);
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
        Background_SetScrollSub(2, 0, 0);
        Background_SetScrollSub(3, 0, 0);
        break;
    case 3:
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(3, 2, 1, 0);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        Background_SetupMain0(0, 1, 0, 1, 0);
        Background_SetupMain1(1, 0, 2, 4, 0);
        Background_SetupMain2(1, 0, 4, 5);
        Background_SetupMain3(1, 0, 6, 6);
        break;
    case 4:
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        Background_SetupMain0(1, 0, 0, 5, 0);
        Background_SetupMain1(1, 0, 2, 4, 0);
        Background_SetupMain2(0, 0, 4, 1);
        Background_SetupMain3(0, 0, 6, 3);
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        break;
    case 11:
    case 14:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Screen_SetMainOnTop(1);
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupMain0(1, 0, 0, 5, 0);
        Background_SetupMain1(1, 0, 2, 4, 0);
        Background_SetupMain2(0, 0, 4, 1);
        Background_SetupMain3(0, 0, 6, 3);
        Background_SetupSub0(0, 0, 0, 5, 0);
        Background_SetupSub1(0, 0, 2, 4, 0);
        Background_SetupSub2(0, 0, 4, 1);
        Background_SetupSub3(0, 0, 6, 3);
        break;
    case 15:
    case 16:
    case 18:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Screen_SetMainOnTop(1);
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupMain0(1, 0, 0, 5, 0);
        Background_SetupMain1(1, 0, 2, 3, 0);
        Background_SetupMain2(0, 0, 4, 2);
        Background_SetupMain3(0, 0, 6, 1);
        Background_SetupSub0(0, 0, 0, 5, 0);
        Background_SetupSub1(0, 0, 2, 3, 0);
        Background_SetupSub2(0, 0, 4, 2);
        Background_SetupSub3(0, 0, 6, 1);
        break;
    case 5:
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub0(0, 0, 0, 5, 0);
        Background_SetupSub1(0, 0, 2, 4, 0);
        Background_SetupSub2(0, 0, 4, 1);
        Background_SetupSub3(0, 0, 6, 3);
        Background_SetScrollSub(0, 0, 0);
        Background_SetScrollSub(1, 0, 0);
        Background_SetScrollSub(2, 0, 0);
        Background_SetScrollSub(3, 0, 0);
        break;
    case 7:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        Video_ResetTilesSub(1, 0, 1, 1, 1);
        Screen_SetMainOnTop(0);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 1, 2, 3);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub3(1, 0, 0, 1);
        Background_SetupSub2(1, 0, 2, 2);
        Background_SetupSub1(1, 0, 4, 3, 0);
        Background_SetupSub0(1, 0, 6, 4, 0);
        Background_SetupMain3(1, 0, 0, 1);
        Background_SetupMain2(1, 0, 2, 2);
        Background_SetupMain1(1, 0, 4, 3, 0);
        Background_SetupMain0(1, 0, 6, 4, 0);
        break;
    case 8:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Video_ResetTilesMain(1, 0, 1, 1, 1);
        Video_ResetTilesSub(1, 0, 1, 1, 1);
        Screen_SetMainOnTop(0);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_3, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_3);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(3, 1, 0, 2);
        Background_SetPrioritiesSub(3, 2, 1, 0);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub0(1, 0, 0, 1, 0);
        Background_SetupSub1(1, 0, 2, 2, 0);
        Background_SetupSub2(1, 0, 4, 3);
        Background_SetupExtendedSub3(1, 0, 6, 5);
        Background_SetupMain0(1, 0, 0, 1, 0);
        Background_SetupMain1(1, 0, 2, 2, 0);
        Background_SetupExtendedMain3(1, 0, 4, 3);
        Background_SetupMain2(1, 0, 6, 4);
        break;
    case 9:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Video_ResetTilesMain(1, 0, 1, 1, 1);
        Video_ResetTilesSub(1, 0, 1, 1, 1);
        Screen_SetMainOnTop(0);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(3, 2, 1, 0);
        Background_SetPrioritiesSub(3, 2, 1, 0);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub0(1, 0, 0, 1, 0);
        Background_SetupSub1(1, 0, 2, 2, 0);
        Background_SetupSub2(1, 0, 4, 3);
        Background_SetupSub3(1, 0, 6, 5);
        Background_SetupMain0(1, 0, 0, 1, 0);
        Background_SetupMain1(1, 0, 2, 2, 0);
        Background_SetupMain2(1, 0, 4, 3);
        Background_SetupMain3(1, 0, 6, 5);
        break;
    case 10:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Video_ResetTilesMain(1, 0, 1, 1, 1);
        Video_ResetTilesSub(1, 0, 1, 1, 1);
        Screen_SetMainOnTop(0);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 2, 1, 3);
        Background_SetPrioritiesSub(3, 2, 1, 0);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub0(1, 0, 0, 1, 0);
        Background_SetupSub1(1, 0, 2, 2, 0);
        Background_SetupSub2(1, 0, 4, 3);
        Background_SetupSub3(1, 0, 6, 5);
        Background_SetupMain3(1, 0, 6, 5);
        Background_SetupMain1(1, 0, 2, 2, 0);
        Background_SetupMain2(1, 0, 4, 3);
        Background_SetupMain0(1, 0, 0, 1, 0);
        break;
    case 12:
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesSub(0, 1, 3, 2);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub2(1, 0, 0, 1);
        Background_SetupSub3(1, 0, 2, 2);
        Background_SetupSub1(1, 0, 4, 3, 0);
        Background_SetupSub0(1, 0, 6, 5, 0);
        break;
    case 13:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        Screen_SetMainOnTop(1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(3, 2, 1, 0);
        Background_SetPrioritiesSub(3, 2, 1, 0);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupSub0(1, 0, 0, 1, 0);
        Background_SetupSub1(1, 0, 2, 3, 0);
        Background_SetupSub2(1, 0, 4, 5);
        Background_SetupSub3(1, 0, 6, 6);
        Background_SetupMain0(1, 0, 0, 1, 0);
        Background_SetupMain1(1, 0, 2, 3, 0);
        Background_SetupMain2(1, 0, 4, 5);
        Background_SetupMain3(1, 0, 6, 6);
        break;
    case 17:
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesMain(0, 1, 3, 2);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        Background_SetupMain2(1, 0, 0, 1);
        Background_SetupMain3(1, 0, 2, 3);
        Background_SetupMain1(1, 0, 4, 4, 0);
        Background_SetupMain0(1, 0, 6, 5, 0);
        Background_SetScrollMain(0, 0, 0);
        Background_SetScrollMain(1, 0, 0);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScrollMain(3, 0, 0);
        break;
    case 19:
        Graphic_ReleaseAll();
        Window_CloseAll();
        Screen_SetMainOnTop(0);
        Video_ResetTilesMain(1, 1, 1, 1, 1);
        Video_ResetTilesSub(1, 1, 1, 1, 1);
        GX_SetBankForBG(GX_VRAM_A);
        GX_SetBankForSubBG(GX_VRAM_C);
        GX_SetBankForOBJ(GX_VRAM_B);
        GX_SetBankForSubOBJ(GX_VRAM_D);
        GX_SetGraphicsMode(GX_DISPMODE_GRAPHICS, GX_BGMODE_0, GX_BG0_AS_2D);
        GXS_SetGraphicsMode(GX_BGMODE_0);
        Sprite_SetMappingMain(GX_OBJVRAMMODE_CHAR_1D_128K);
        Sprite_SetMappingSub(GX_OBJVRAMMODE_CHAR_1D_128K);
        Video_SetLayersMain(VIDEO_ALL_LAYERS);
        Video_SetLayersSub(VIDEO_ALL_LAYERS);
        Background_SetPrioritiesSub(0, 1, 2, 3);
        Window_SetLayersMain(0, 2);
        Background_SetPrioritiesMain(0, 3, 1, 2);
        Background_SetScrollMain(2, 0, 0);
        Background_SetScreenBase(0);
        Background_SetCharBase(0);
        GX_SetBankForBGExtPltt(GX_VRAM_E);
        GX_SetBankForOBJExtPltt(GX_VRAM_F);
        GX_SetBankForSubBGExtPltt(GX_VRAM_H);
        GX_SetBankForSubOBJExtPltt(GX_VRAM_I);
        Background_SetupMain0(1, 0, 0, 5, 0);
        Background_SetupMain1(1, 0, 2, 4, 0);
        Background_SetupMain2(1, 0, 4, 1);
        Background_SetupMain3(0, 0, 6, 3);
        Background_SetupSub0(0, 0, 0, 5, 0);
        Background_SetupSub1(0, 0, 2, 4, 0);
        Background_SetupSub2(0, 0, 4, 1);
        Background_SetupSub3(0, 0, 6, 3);
        break;
    }
}

/* 0x02030218 1 = the main screen is the upper one. */
void Screen_SetMainOnTop(s16 onTop)
{
    u16 *reg = (u16 *)REG_POWCNT_ADDR;
    *reg = (*reg & ~0x8000) | (onTop << 15);
}

/* 0x02030234 how the tiles of the sprites lie in video memory; the bits of the display control register as they are. */
void Sprite_SetMappingMain(u32 mapping)
{
    reg_GX_DISPCNT = (reg_GX_DISPCNT & 0xFFCFFFEF) | mapping;
}

/* 0x02030254 */
void Sprite_SetMappingSub(u32 mapping) {
    volatile u32 *reg = (volatile u32 *)REG_DB_DISPCNT_ADDR;
    *reg = (*reg & 0xFFCFFFEF) | mapping;
}

/* 0x02030278 where the maps of the main screen start, in steps of 64 KB. */
void Background_SetScreenBase(s32 base) {
    u32 *reg = (u32 *)REG_DISPCNT_ADDR;
    *reg = (*reg & ~0x38000000) | (base << 27);
}

/* 0x02030290 where the tiles of the main screen start, in steps of 64 KB. */
void Background_SetCharBase(s32 base) {
    u32 *reg = (u32 *)REG_DISPCNT_ADDR;
    *reg = (*reg & ~0x07000000) | (base << 24);
}

/* The ten functions below write the control register of one background; its priority stays. size: 0 to 3, map: place of the map in
 * steps of 2 KB, tiles: place of the tiles in steps of 16 KB, paletteSlot: which extended palette the backgrounds 0 and 1 take. */

/* 0x020302A8 */
void Background_SetupSub3(s16 size, s16 colors256, s16 map, s16 tiles)
{
    u16 *reg = (u16 *)REG_DB_BG3CNT_ADDR;

    *reg = (*reg & BG_CONTROL_KEEP) | size << 14 | colors256 << 7 | map << 8 | tiles << 2;
}

/* 0x020302D4 */
void Background_SetupSub2(s16 size, s16 colors256, s16 map, s16 tiles)
{
    u16 *reg = (u16 *)REG_DB_BG2CNT_ADDR;

    *reg = (*reg & BG_CONTROL_KEEP) | size << 14 | colors256 << 7 | map << 8 | tiles << 2;
}

/* 0x02030300 */
void Background_SetupSub1(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot)
{
    u16 *reg = (u16 *)REG_DB_BG1CNT_ADDR;
    *reg = (*reg & BG_CONTROL_KEEP) | (size << 14) | (colors256 << 7) | (map << 8) | (tiles << 2) | (paletteSlot << 13);
}

/* 0x02030334 */
void Background_SetupSub0(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot)
{
    u16 *reg = (u16 *)REG_DB_BG0CNT_ADDR;
    *reg = (*reg & BG_CONTROL_KEEP) | (size << 14) | (colors256 << 7) | (map << 8) | (tiles << 2) | (paletteSlot << 13);
}

/* 0x02030368 */
void Background_SetupMain3(s16 size, s16 colors256, s16 map, s16 tiles)
{
    u16 *reg = (u16 *)REG_BG3CNT_ADDR;

    *reg = (*reg & BG_CONTROL_KEEP) | size << 14 | colors256 << 7 | map << 8 | tiles << 2;
}

/* 0x02030394 */
void Background_SetupMain1(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot)
{
    u16 *reg = (u16 *)REG_BG1CNT_ADDR;
    *reg = (*reg & BG_CONTROL_KEEP) | (size << 14) | (colors256 << 7) | (map << 8) | (tiles << 2) | (paletteSlot << 13);
}

/* 0x020303C8 */
void Background_SetupMain2(s16 size, s16 colors256, s16 map, s16 tiles)
{
    u16 *reg = (u16 *)REG_BG2CNT_ADDR;

    *reg = (*reg & BG_CONTROL_KEEP) | size << 14 | colors256 << 7 | map << 8 | tiles << 2;
}

/* 0x020303F4 */
void Background_SetupMain0(s32 size, s32 colors256, s32 map, s32 tiles, s32 paletteSlot)
{
    u16 *reg = (u16 *)REG_BG0CNT_ADDR;
    *reg = (*reg & BG_CONTROL_KEEP) | (size << 14) | (colors256 << 7) | (map << 8) | (tiles << 2) | (paletteSlot << 13);
}

/* 0x02030428 the same for a background that can be rotated; wrap: it repeats beyond its edges. */
void Background_SetupExtendedSub3(s16 size, s16 wrap, s16 map, s16 tiles)
{
    u16 *reg = (u16 *)REG_DB_BG3CNT_ADDR;

    *reg = (*reg & BG_CONTROL_KEEP) | size << 14 | tiles << 2 | map << 8 | wrap << 13;
}

/* 0x02030454 */
void Background_SetupExtendedMain3(s16 size, s16 wrap, s16 map, s16 tiles)
{
    u16 *reg = (u16 *)REG_BG3CNT_ADDR;

    *reg = (*reg & BG_CONTROL_KEEP) | size << 14 | tiles << 2 | map << 8 | wrap << 13;
}

/* 0x02030480 */
void Digimon_SetName(s32 id, u16 *name)
{
    DigimonData *digimon = Digimon_Find(id);
    Text_Copy(name, (u16 *)digimon->name);
}

/* 0x020304A0 gives a Digimon the name of its species. */
void Digimon_ResetName(DigimonData *digimon)
{
    __memcpy(digimon->name, Species_GetName(digimon->species), sizeof(digimon->name));
    digimon->name[8] = -1;
}

/* 0x020304EC */
u16 *Digimon_GetName(void *digimon)
{
    DigimonData *data = digimon;
    return (u16 *)data->name;
}

/* 0x020304F4 number of Digimon the player has. */
s32 Digimon_CountOwned(void)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = 0; i < MAX_DIGIMON; i++) {
        DigimonData *digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0) {
            count++;
        }
    }
    return count;
}

/* 0x02030528 where a Digimon is: DIGIMON_ON_FARM, DIGIMON_IN_PARTY ... */
s32 Digimon_GetPlace(s32 id)
{
    s32 place;
    void *farm;
    if (Digimon_Find(id) == 0) return DIGIMON_NOT_OWNED;
    place = Party_Find(id);
    farm = Farm_FindByMember(id);
    if (place != -1) return DIGIMON_IN_PARTY;
    if (farm != 0) return DIGIMON_ON_FARM;
    return DIGIMON_IN_BANK;
}

/* 0x02030574 */
s32 Digimon_CountSpecies(s32 species)
{
    s32 i;
    s32 count;
    count = 0;
    for (i = 0; i < MAX_DIGIMON; i++) {
        DigimonData *digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0 && digimon->species == species) {
            count++;
        }
    }
    return count;
}

/* 0x020305B8 */
s32 Digimon_CountPersonality(u8 personality)
{
    s32 i;
    s32 count;
    count = 0;
    for (i = 0; i < MAX_DIGIMON; i++) {
        DigimonData *digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0 && digimon->personality == personality) {
            count++;
        }
    }
    return count;
}

/* 0x020305FC */
s32 Digimon_CountFamily(u8 family)
{
    s32 i;
    s32 count;
    count = 0;
    for (i = 0; i < MAX_DIGIMON; i++) {
        DigimonData *digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0 && digimon->family == family) {
            count++;
        }
    }
    return count;
}

/* 0x02030640 */
s32 Digimon_CountStage(u8 stage)
{
    s32 i;
    s32 count;

    if (stage == STAGE_UNUSED) {
        stage = STAGE_ULTIMATE;
    }
    count = 0;
    for (i = 0; i < MAX_DIGIMON; i++) {
        DigimonData *digimon = Digimon_GetByIndex(i);
        u32 own = digimon->stage;
        if (own == STAGE_UNUSED) {
            own = STAGE_ULTIMATE;
        }
        if (digimon->id != 0 && own == stage) {
            count++;
        }
    }
    return count;
}

/* 0x02030698 number of the map character of a species. */
s32 Species_GetCharacter(s32 species)
{
    return gSpeciesLinks[species].character;
}

/* 0x020306A8 the first species with this map character, -1 if there is none. */
s32 Species_FindByCharacter(s32 character)
{
    s32 i;

    for (i = 0; i < SPECIES_LINK_COUNT; i++) {
        if (character == gSpeciesLinks[i].character) {
            return i;
        }
    }
    return SPECIES_NONE;
}

/* 0x020306DC */
s32 Species_GetBattleSprite(s32 species)
{
    return gSpeciesLinks[species].battleSprite;
}

/* 0x020306EC the picture shown beside a name or the status. */
u16 Species_GetFace(s32 species)
{
    return gSpeciesLinks[species].face;
}

/* 0x02030700 the picture in the battle's row of icons. */
u16 Species_GetBattleIcon(s32 species)
{
    return gSpeciesLinks[species].battleIcon;
}

/* 0x02030714 the stage follows from the number of the species. The numbers between the ranges belong to no Digimon. */
s32 Species_GetStage(s32 species)
{
    if (species >= IN_TRAINING_FIRST && species < IN_TRAINING_END) {
        return STAGE_IN_TRAINING;
    }
    if (species >= ROOKIE_FIRST && species < ROOKIE_END) {
        return STAGE_ROOKIE;
    }
    if (species >= CHAMPION_FIRST && species < CHAMPION_END) {
        return STAGE_CHAMPION;
    }
    if (species >= ULTIMATE_FIRST && species < ULTIMATE_END) {
        return STAGE_ULTIMATE;
    }
    if (species >= MEGA_FIRST && species < MEGA_END) {
        return STAGE_MEGA;
    }
    return STAGE_IN_TRAINING;
}

/* 0x02030794 the same as index into gStageIconAnims. */
s32 Species_GetIconStage(s32 species)
{
    if (species >= 0 && species < 64) {
        return STAGE_UNUSED;
    }
    return Species_GetStage(species);
}

/* 0x020307B4 the characters 0 and 1 stand for the hero: 0 is drawn as 2 or 3 (27 poses), 1 as 6 or 7 (the same with 60 poses); which
 * hero it is says FLAG_SECOND_HERO. Every other number stays. */
u16 Player_GetCharacter(u16 character)
{
    switch (character) {
    case 1:
        if (Flag_Test(FLAG_SECOND_HERO) != 0) {
            return 7;
        }
        return 6;
    case 0:
        if (Flag_Test(FLAG_SECOND_HERO) != 0) {
            return 3;
        }
        return 2;
    }
    return character;
}

/* 0x020307FC height of a stage, index into gDegenerateAptitudeBonus. Hangs for any other number. */
s32 Stage_GetRank(s32 stage)
{
    switch (stage) {
    case STAGE_IN_TRAINING:
        return 0;
    case STAGE_ROOKIE:
        return 1;
    case STAGE_CHAMPION:
        return 2;
    case STAGE_ULTIMATE:
    case STAGE_UNUSED:
        return 3;
    case STAGE_MEGA:
        return 4;
    default:
        while (1) {
        }
    }
}

/* 0x02030850 */
s32 Species_GetFamily(s32 species)
{
    if (species < 0 || species >= FAMILY_KNOWN_END) {
        return -1;
    }
    return ((Species *)Species_GetRecord(species))->family;
}

/* 0x02030880 */
void SaveData_ClearDigimon(SaveData *save)
{
    s32 i;
    DigimonData *digimon = save->digimon;

    for (i = 0; i < MAX_DIGIMON; i++) {
        digimon->species = SPECIES_NONE;
        digimon++;
    }
}

/* 0x020308A4 empties the three lists of the bag: equipment, items, key items. */
void SaveData_ClearBag(SaveData *save)
{
    s32 i;
    BagStack *stacks = save->itemStacks;
    u16 *keyItems = save->keyItems;
    ItemSlot *slot = save->equipment;

    for (i = 0; i < BAG_EQUIPS; i++) {
        slot->kind = NO_ITEM;
        slot++;
    }
    for (i = 0; i < BAG_STACKS; i++) {
        stacks[i].id = NO_ITEM;
    }
    for (i = 0; i < BAG_KEY_ITEMS; i++) {
        keyItems[i] = NO_ITEM;
    }
}

/* 0x02030918 one of the personalities whose bits are set, by chance. */
u8 Personality_Choose(u32 mask)
{
    u8 list[PERSONALITY_COUNT];
    u16 count = 0;
    s32 i;

    for (i = 0; i < PERSONALITY_COUNT; i++) {
        if ((mask & (1 << i)) != 0) {
            list[count] = i;
            count++;
        }
    }
    return list[(u8)(Random_Below(0xffff) % count)];
}

/* ---- the party ---- */

/* 0x0203097C */
void Party_Clear(void)
{
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        gSaveData.party[i] = 0;
    }
}

/* 0x020309A4 */
void Party_SetId(s32 place, s32 id)
{
    gSaveData.party[place] = id;
}

/* 0x020309B4 takes a Digimon out of the party with its equipment. If that leaves fewer than three active ones, the first of the
 * reserve moves up. Answers the place it had, -1 if it was not in the party. */
s32 Party_Remove(s32 id)
{
    s32 *party = gSaveData.party;
    s32 i;
    s32 active;
    s32 j;
    s32 place;

    for (i = 0; i < PARTY_SIZE; i++) {
        if (id == party[i]) {
            party[i] = 0;
            break;
        }
    }
    if (i == PARTY_SIZE) {
        return -1;
    }
    Bag_TakeOffEquip(id, 2);
    Bag_TakeOffEquip(id, 1);
    Bag_TakeOffEquip(id, 0);
    if (i < PARTY_ACTIVE) {
        active = 0;
        for (place = 0; place < PARTY_ACTIVE; place++) {
            if (party[place] != 0) {
                active++;
            }
        }
        if (active < 3) {
            for (j = 0; j < PARTY_SIZE - PARTY_ACTIVE; j++) {
                if (party[PARTY_ACTIVE + j] != 0) {
                    for (place = 0; party[place] != 0; place++) {
                    }
                    party[place] = party[PARTY_ACTIVE + j];
                    party[PARTY_ACTIVE + j] = 0;
                    break;
                }
            }
        }
    }
    if (i == PARTY_SIZE) {
        i = -1;
    }
    return i;
}

/* 0x02030AB0 the same, but nobody moves up. */
s32 Party_RemoveOnly(s32 id)
{
    s32 *party = gSaveData.party;
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        if (id == party[i]) {
            party[i] = 0;
            break;
        }
    }
    if (i == PARTY_SIZE) {
        return -1;
    }
    Bag_TakeOffEquip(id, 2);
    Bag_TakeOffEquip(id, 1);
    Bag_TakeOffEquip(id, 0);
    return i;
}

/* 0x02030B1C */
s32 Party_GetId(s32 place)
{
    return gSaveData.party[place];
}

/* 0x02030B2C the place of a Digimon in the party, -1 if it is not there. */
s32 Party_Find(s32 id)
{
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        if (id == gSaveData.party[i]) {
            break;
        }
    }
    if (i == PARTY_SIZE) {
        i = -1;
    }
    return i;
}

/* 0x02030B64 sets flags DIGIMON_... */
void Digimon_AddFlagsById(s32 id, u16 flags)
{
    DigimonData *digimon = Digimon_Find(id);
    Digimon_AddFlags(digimon, flags);
}

/* 0x02030B7C */
void Digimon_AddFlags(void *digimon, u16 flags)
{
    DigimonData *data = digimon;
    if (data == 0) {
        return;
    }
    data->flags = data->flags | flags;
}

/* 0x02030B98 clears flags of the Digimon with this id - of all Digimon if there is none, because of the next function. */
void Digimon_ClearFlagsById(s32 id, u16 flags)
{
    DigimonData *digimon = Digimon_Find(id);
    Digimon_ClearFlags(digimon, flags);
}

/* 0x02030BB0 clears flags of a Digimon, with 0 those of all Digimon of the player. */
void Digimon_ClearFlags(void *digimon, u16 flags)
{
    DigimonData *data = digimon;
    if (data == 0) {
        s32 i;
        for (i = 0; i < MAX_DIGIMON; i++) {
            if (gSaveData.digimon[i].id != 0) {
                gSaveData.digimon[i].flags &= ~flags;
            }
        }
        return;
    }
    data->flags &= ~flags;
}

/* 0x02030C10 */
u16 Digimon_GetFlagsById(s32 id)
{
    return Digimon_GetFlags(Digimon_Find(id));
}

/* 0x02030C20 */
u16 Digimon_GetFlags(void *digimon)
{
    DigimonData *data = digimon;
    if (data != NULL) {
        return data->flags;
    }
    return 0;
}

/* 0x02030C34 */
s32 Party_Count(void)
{
    s32 i;
    s32 count;

    for (i = 0, count = 0; i < PARTY_SIZE; i++) {
        if (gSaveData.party[i] != 0) {
            count++;
        }
    }
    return count;
}

/* ---- making and changing a Digimon ---- */

/* 0x02030C64 gives the player a new Digimon of a species, with the first of its moves only. Answers the number of its record, for
 * Digimon_GetByIndex, or -1 if there is no room. */
s32 Digimon_Create(s32 species)
{
    s32 i;
    DigimonData *digimon;
    DigimonData *list = gSaveData.digimon;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (list[i].id == 0) {
            digimon = &list[i];
            MI_CpuFill8(digimon, 0, sizeof(DigimonData));
            list[i].id = SaveData_NextId();
            Digimon_Init(species, digimon);
            list[i].moves[1] = NO_MOVE;
            list[i].moves[2] = NO_MOVE;
            list[i].moves[3] = NO_MOVE;
            list[i].expToNextLevel = Digimon_GetLevelExpById(list[i].id, list[i].level);
            Species_SetOwned(species);
            Lineage_Init(&digimon->lineage);
            Record_UpdateOwned();
            return i;
        }
    }
    return -1;
}

/* 0x02030D14 removes a Digimon from party, farm and save. */
void Digimon_Delete(s32 id)
{
    DigimonData *digimon = Digimon_Find(id);

    if (digimon == 0) {
        return;
    }
    Party_Remove(id);
    Farm_RemoveMember(id);
    digimon->id = 0;
}

/* 0x02030D44 fills a record with the first values of a species. id, ailment, farmEvents and lineage are left as they are. */
void Digimon_Init(s32 species, void *digimon)
{
    DigimonData *data = digimon;
    Species *base;
    u16 *name;
    s32 i;

    base = Species_GetRecord(species);
    name = Species_GetName(species);
    data->species = species;
    __memcpy(data->name, name, 8 * sizeof(u16));
    data->name[8] = -1;
    data->family = base->family;
    data->expCurve = base->expCurve;
    data->growth = base->growth;
    data->personality = Personality_Choose(base->personalities);
    data->stage = Species_GetStage(species);
    data->traits[0] = base->traits[0];
    data->traits[1] = base->traits[1];
    data->traits[2] = base->traits[2];
    data->traits[3] = base->traits[3];
    for (i = 0; i < TRAITS_PER_DIGIMON; i++) {
        if (data->traits[i] == NO_SPECIES_TRAIT) {
            data->traits[i] = NO_TRAIT;
        }
    }
    data->traitSpecies[0] = species;
    data->traitSpecies[1] = SPECIES_NONE;
    data->traitSpecies[2] = SPECIES_NONE;
    data->traitSpecies[3] = SPECIES_NONE;
    data->moves[0] = base->learnMoves[0];
    data->moves[1] = base->learnMoves[1];
    data->moves[2] = base->learnMoves[2];
    data->moves[3] = base->learnMoves[3];
    data->moves[4] = NO_MOVE;
    data->moves[5] = NO_MOVE;
    data->moves[6] = NO_MOVE;
    data->learnedMoves[0] = NO_MOVE;
    data->learnedMoves[1] = NO_MOVE;
    data->learnedMoves[2] = NO_MOVE;
    data->learnedMoves[3] = NO_MOVE;
    data->learnedMoves[4] = NO_MOVE;
    data->learnedMoves[5] = NO_MOVE;
    data->learnedMoves[6] = NO_MOVE;
    data->resist[0] = base->resist[0];
    data->resist[1] = base->resist[1];
    data->resist[2] = base->resist[2];
    data->resist[3] = base->resist[3];
    data->resist[4] = base->resist[4];
    data->resist[5] = base->resist[5];
    data->resist[6] = base->resist[6];
    data->resist[7] = base->resist[7];
    data->hp = base->hp;
    data->hpMax = base->hp;
    data->mp = base->mp;
    data->mpMax = base->mp;
    data->stat[0] = base->stat[0];
    data->stat[1] = base->stat[1];
    data->stat[2] = base->stat[2];
    data->stat[3] = base->stat[3];
    data->evasion = base->evasion;
    data->aptitude = base->aptitude;
    data->friendship = 33;
    data->stress = 0;
    data->level = base->level;
    data->expToNextLevel = Digimon_GetLevelExp(data, data->level);
    data->ownerPlayerId = 0;
    data->flags = 0;
    for (i = 0; i < FAMILY_COUNT; i++) {
        data->exp[i] = 0;
    }
    for (i = 0; i < FARM_FAMILY_COUNT; i++) {
        data->farmExp[i] = 0;
    }
    EvoLine_Init(&data->line, species);
}

/* 0x02030F78 starts the history of a Digimon: its species, and for each lower stage the form it comes from by /dat/sk. */
void EvoLine_Init(EvoLine *line, s32 species)
{
    s32 count;
    s32 stage;
    s32 i;
    EvoData *evolution;

    stage = Species_GetStage(species);
    line->stages = 0;
    switch (stage) {
    case STAGE_IN_TRAINING:
        line->stages |= OPEN_FROM_CHAMPION;
        line->stage = STAGE_IN_TRAINING;
        count = 1;
        break;
    case STAGE_ROOKIE:
        line->stages |= OPEN_FROM_ULTIMATE;
        line->stage = STAGE_ROOKIE;
        count = 2;
        break;
    case STAGE_CHAMPION:
        line->stages |= OPEN_FROM_MEGA;
        line->stage = STAGE_CHAMPION;
        count = 3;
        break;
    case STAGE_ULTIMATE:
    case STAGE_UNUSED:
        line->stage = STAGE_ULTIMATE;
        count = 4;
        break;
    case STAGE_MEGA:
        line->stage = STAGE_MEGA;
        count = 5;
        break;
    }
    Bits_Set(species, line->seen);
    memset(line->species, SPECIES_NONE, sizeof(line->species));
    evolution = Evolution_GetRecord(species);
    i = count - 1;
    line->species[i] = species;
    for (; i >= 1; i--) {
        if (evolution->from == SPECIES_NONE) {
            return;
        }
        Bits_Set(evolution->from, line->seen);
        line->species[i - 1] = evolution->from;
        evolution = Evolution_GetRecord(evolution->from);
    }
}

/* 0x0203109C turns a Digimon into a species of the next stage; nothing if the stage does not fit. HP, MP and the four stats are the
 * old ones times gDigivolveRates; name, friendship, experience and the first four moves stay, level and traits are those of the
 * new species. newTrait gets its first trait. Always answers 0. */
s32 Digimon_Digivolve(DigimonData *digimon, s32 species, void *newTrait)
{
    s16 *trait = newTrait;
    EvoLine *line;
    Species *base;
    DigimonData *next;
    const GrowthRate *growth;
    u8 from;
    u8 to;
    s32 slot;
    s32 i;
    s32 value;

    *trait = NO_TRAIT;
    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return 0;
    }

    line = &digimon->line;
    from = Species_GetStage(digimon->species);
    to = Species_GetStage(species);
    slot = 0;
    switch (from) {
    case STAGE_IN_TRAINING:
        if (to != STAGE_ROOKIE) {
            return 0;
        }
        slot = 1;
        break;
    case STAGE_ROOKIE:
        if (to != STAGE_CHAMPION) {
            return 0;
        }
        slot = 2;
        break;
    case STAGE_CHAMPION:
        if (to != STAGE_ULTIMATE && to != STAGE_UNUSED) {
            return 0;
        }
        slot = 3;
        break;
    case STAGE_ULTIMATE:
    case STAGE_UNUSED:
        if (to != STAGE_MEGA) {
            return 0;
        }
        slot = 4;
        break;
    case STAGE_MEGA:
        return 0;
    }

    switch (line->stage) {
    case STAGE_IN_TRAINING:
        line->stage = to;
        line->stages = OPEN_FROM_ULTIMATE;
        break;
    case STAGE_ROOKIE:
        line->stage = to;
        line->stages = OPEN_FROM_MEGA;
        break;
    case STAGE_CHAMPION:
        line->stage = to;
        line->stages = 0;
        break;
    case STAGE_ULTIMATE:
    case STAGE_UNUSED:
        line->stage = to;
        line->stages = 0;
        break;
    case STAGE_MEGA:
        break;
    }
    if (slot == 0) {
        return 0;
    }

    Bits_Set(species, line->seen);
    line->species[slot] = species;
    base = Species_GetRecord(species);
    next = Video_AllocForFrame(sizeof(DigimonData));
    memcpy(next, digimon, sizeof(DigimonData));
    next->species = species;
    next->family = base->family;
    next->expCurve = base->expCurve;
    next->growth = base->growth;
    next->personality = Personality_Choose(base->personalities);
    next->stage = Species_GetStage(species);
    next->traits[0] = base->traits[0];
    next->traits[1] = base->traits[1];
    next->traits[2] = base->traits[2];
    next->traits[3] = base->traits[3];
    for (i = 0; i < TRAITS_PER_DIGIMON; i++) {
        if (next->traits[i] == NO_SPECIES_TRAIT) {
            next->traits[i] = NO_TRAIT;
        }
    }
    *trait = base->traits[0];
    next->moves[0] = digimon->moves[0];
    next->moves[1] = digimon->moves[1];
    next->moves[2] = digimon->moves[2];
    next->moves[3] = digimon->moves[3];
    next->moves[4] = NO_MOVE;
    next->moves[5] = NO_MOVE;
    next->moves[6] = NO_MOVE;
    next->learnedMoves[0] = NO_MOVE;
    next->learnedMoves[1] = NO_MOVE;
    next->learnedMoves[2] = NO_MOVE;
    next->learnedMoves[3] = NO_MOVE;
    next->learnedMoves[4] = NO_MOVE;
    next->learnedMoves[5] = NO_MOVE;
    next->learnedMoves[6] = NO_MOVE;
    next->resist[0] = base->resist[0];
    next->resist[1] = base->resist[1];
    next->resist[2] = base->resist[2];
    next->resist[3] = base->resist[3];
    next->resist[4] = base->resist[4];
    next->resist[5] = base->resist[5];
    next->resist[6] = base->resist[6];
    next->resist[7] = base->resist[7];
    next->hp = base->hp;
    next->hpMax = base->hp;
    next->mp = base->mp;
    next->mpMax = base->mp;
    next->stat[0] = base->stat[0];
    next->stat[1] = base->stat[1];
    next->stat[2] = base->stat[2];
    next->stat[3] = base->stat[3];
    next->evasion = base->evasion;
    next->aptitude = base->aptitude;
    next->stress = 0;
    next->level = base->level;

    growth = &gDigivolveRates[next->growth];

    value = digimon->stat[0] * growth->stat[0] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[0] = value;

    value = digimon->stat[1] * growth->stat[1] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[1] = value;

    value = digimon->stat[2] * growth->stat[2] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[2] = value;

    value = digimon->stat[3] * growth->stat[3] / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[3] = value;

    value = digimon->hpMax * growth->hp / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_HP_MP) {
        value = MAX_HP_MP;
    }
    next->hpMax = (s16)value;
    next->hp = (s16)value;

    value = digimon->mpMax * growth->mp / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_HP_MP) {
        value = MAX_HP_MP;
    }
    next->mpMax = value;
    next->mp = next->mpMax;

    if (digimon->aptitude > next->aptitude) {
        next->aptitude = digimon->aptitude;
    }
    next->expToNextLevel = Digimon_GetLevelExp(next, next->level);
    memcpy(digimon, next, sizeof(DigimonData));
    return 0;
}

/* The larger of the old and the new form's value, raised by the bonus */
static inline long RaiseLarger(const long next, const long old, const long bonus)
{
    if (old < next) {
        return next + bonus;
    }
    return old + bonus;
}

/* 0x0203154C turns a Digimon back into an earlier form. HP, MP and the stats are the old ones times gDegenerateRates, less 10
 * percent for every stage more than one; the aptitude rises by gDegenerateAptitudeBonus, up to 99. Else as Digimon_Digivolve. */
s32 Digimon_Degenerate(DigimonData *digimon, s32 species, void *newTrait)
{
    s16 *trait = newTrait;
    Species *base;
    DigimonData *next;
    EvoLine *line;
    const GrowthRate *growth;
    u8 to;
    u8 from;
    long fromRank;
    long toRank;
    long bonus;
    long value;
    long aptitude;
    long i;
    long slot;

    *trait = NO_TRAIT;
    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return 0;
    }

    line = &digimon->line;
    from = (u8)Species_GetStage(digimon->species);
    to = (u8)Species_GetStage(species);
    fromRank = Stage_GetRank(from);
    toRank = Stage_GetRank(to);

    slot = -1;
    switch (to) {
    case STAGE_IN_TRAINING:
        slot = 0;
        break;
    case STAGE_ROOKIE:
        slot = 1;
        break;
    case STAGE_CHAMPION:
        slot = 2;
        break;
    case STAGE_ULTIMATE:
    case STAGE_UNUSED:
        slot = 3;
        break;
    case STAGE_MEGA:
        return 0;
    default:
        break;
    }
    if (slot == -1) {
        return 0;
    }

    line->species[slot] = species;
    for (slot++; slot < STAGE_PLACES; slot++) {
        line->species[slot] = SPECIES_NONE;
    }

    base = Species_GetRecord(species);
    next = Video_AllocForFrame(sizeof(DigimonData));
    memcpy(next, digimon, sizeof(DigimonData));
    next->species = species;
    next->family = base->family;
    next->expCurve = base->expCurve;
    next->growth = base->growth;
    next->personality = Personality_Choose(base->personalities);
    next->stage = (u8)Species_GetStage(species);
    next->traits[0] = base->traits[0];
    next->traits[1] = base->traits[1];
    next->traits[2] = base->traits[2];
    next->traits[3] = base->traits[3];
    for (i = 0; i < TRAITS_PER_DIGIMON; i++) {
        if (next->traits[i] == NO_SPECIES_TRAIT) {
            next->traits[i] = NO_TRAIT;
        }
    }
    *trait = base->traits[0];
    next->moves[0] = digimon->moves[0];
    next->moves[1] = digimon->moves[1];
    next->moves[2] = digimon->moves[2];
    next->moves[3] = digimon->moves[3];
    next->moves[4] = NO_MOVE;
    next->moves[5] = NO_MOVE;
    next->moves[6] = NO_MOVE;
    next->learnedMoves[0] = NO_MOVE;
    next->learnedMoves[1] = NO_MOVE;
    next->learnedMoves[2] = NO_MOVE;
    next->learnedMoves[3] = NO_MOVE;
    next->learnedMoves[4] = NO_MOVE;
    next->learnedMoves[5] = NO_MOVE;
    next->learnedMoves[6] = NO_MOVE;
    next->resist[0] = base->resist[0];
    next->resist[1] = base->resist[1];
    next->resist[2] = base->resist[2];
    next->resist[3] = base->resist[3];
    next->resist[4] = base->resist[4];
    next->resist[5] = base->resist[5];
    next->resist[6] = base->resist[6];
    next->resist[7] = base->resist[7];
    next->hp = base->hp;
    next->hpMax = base->hp;
    next->mp = base->mp;
    next->mpMax = base->mp;
    next->stat[0] = base->stat[0];
    next->stat[1] = base->stat[1];
    next->stat[2] = base->stat[2];
    next->stat[3] = base->stat[3];
    next->evasion = base->evasion;
    next->aptitude = base->aptitude;
    next->stress = 0;
    next->level = base->level;

    growth = &gDegenerateRates[next->growth];

    bonus = gDegenerateAptitudeBonus[Stage_GetRank(from)][Stage_GetRank(to)];

    value = ((growth->stat[0] - (fromRank - toRank - 1) * 10) * digimon->stat[0]) / 100;
    if (value < 1) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[0] = value;

    value = ((growth->stat[1] - (fromRank - toRank - 1) * 10) * digimon->stat[1]) / 100;
    if (value < 1) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[1] = value;

    value = ((growth->stat[2] - (fromRank - toRank - 1) * 10) * digimon->stat[2]) / 100;
    if (value < 1) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[2] = value;

    value = ((growth->stat[3] - (fromRank - toRank - 1) * 10) * digimon->stat[3]) / 100;
    if (value < 1) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[3] = value;

    value = ((growth->hp - (fromRank - toRank - 1) * 10) * digimon->hpMax) / 100;
    if (value < 1) {
        value = 1;
    } else if (value > MAX_HP_MP) {
        value = MAX_HP_MP;
    }
    next->hpMax = (s16)value;
    next->hp = (s16)value;

    value = ((growth->mp - (fromRank - toRank - 1) * 10) * digimon->mpMax) / 100;
    if (value < 1) {
        value = 1;
    } else if (value > MAX_HP_MP) {
        value = MAX_HP_MP;
    }
    next->mpMax = value;
    next->mp = next->mpMax;

    next->aptitude = RaiseLarger(next->aptitude, digimon->aptitude, bonus);
    aptitude = next->aptitude;
    if (aptitude < 1) {
        next->aptitude = 1;
    } else if (aptitude > MAX_LEVEL) {
        next->aptitude = MAX_LEVEL;
    }

    next->expToNextLevel = Digimon_GetLevelExp(next, next->level);
    memcpy(digimon, next, sizeof(DigimonData));
    return 0;
}

/* 0x02031A14 turns a Digimon into any species with the rates of a digivolution, whatever its stage. Its history starts anew and its
 * equipment is taken off. The DigiLab PC (ov08) uses it. */
s32 Digimon_ChangeUp(DigimonData *digimon, s32 species, s16 *newTrait)
{
    Species *base;
    DigimonData *next;
    const GrowthRate *growth;
    s32 i;
    s32 value;

    *newTrait = NO_TRAIT;
    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return 0;
    }
    Species_GetStage(digimon->species);
    Species_GetStage(species);
    Bag_TakeOffEquip(digimon->id, 2);
    Bag_TakeOffEquip(digimon->id, 1);
    Bag_TakeOffEquip(digimon->id, 0);
    EvoLine_Init(&digimon->line, species);
    base = Species_GetRecord(species);
    next = Video_AllocForFrame(sizeof(DigimonData));
    memcpy(next, digimon, sizeof(DigimonData));
    next->species = species;
    next->family = base->family;
    next->expCurve = base->expCurve;
    next->growth = base->growth;
    next->personality = Personality_Choose(base->personalities);
    next->stage = Species_GetStage(species);
    next->traits[0] = base->traits[0];
    next->traits[1] = base->traits[1];
    next->traits[2] = base->traits[2];
    next->traits[3] = base->traits[3];
    for (i = 0; i < TRAITS_PER_DIGIMON; i++) {
        if (next->traits[i] == NO_SPECIES_TRAIT) {
            next->traits[i] = NO_TRAIT;
        }
    }
    *newTrait = base->traits[0];
    for (i = 0; i < LEARN_MOVES; i++) {
        next->moves[i] = digimon->moves[i];
    }
    for (i = LEARN_MOVES; i < MOVES_PER_DIGIMON; i++) {
        next->moves[i] = NO_MOVE;
    }
    for (i = 0; i < MOVES_PER_DIGIMON; i++) {
        next->learnedMoves[i] = NO_MOVE;
    }
    for (i = 0; i < ELEMENT_COUNT; i++) {
        next->resist[i] = base->resist[i];
    }
    next->hp = base->hp;
    next->hpMax = base->hp;
    next->mp = base->mp;
    next->mpMax = base->mp;
    next->stat[0] = base->stat[0];
    next->stat[1] = base->stat[1];
    next->stat[2] = base->stat[2];
    next->stat[3] = base->stat[3];
    next->evasion = base->evasion;
    next->aptitude = base->aptitude;
    next->stress = 0;
    next->level = base->level;
    growth = &gDigivolveRates[next->growth];
    value = (digimon->stat[0] * growth->stat[0]) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[0] = value;
    value = (digimon->stat[1] * growth->stat[1]) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[1] = value;
    value = (digimon->stat[2] * growth->stat[2]) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[2] = value;
    value = (digimon->stat[3] * growth->stat[3]) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_STAT) {
        value = MAX_STAT;
    }
    next->stat[3] = value;
    value = (digimon->hpMax * growth->hp) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_HP_MP) {
        value = MAX_HP_MP;
    }
    next->hp = next->hpMax = (s16)value;
    value = (digimon->mpMax * growth->mp) / 100;
    if (value <= 0) {
        value = 1;
    } else if (value > MAX_HP_MP) {
        value = MAX_HP_MP;
    }
    next->mpMax = value;
    next->mp = next->mpMax;
    if (digimon->aptitude > next->aptitude) {
        next->aptitude = digimon->aptitude;
    }
    next->expToNextLevel = Digimon_GetLevelExp(next, next->level);
    memcpy(digimon, next, sizeof(DigimonData));
    return 0;
}

/* Scales a stat by a percentage and keeps it in 1..max. */
static inline s16 ScaleStat(s32 value, s32 percent, s32 max)
{
    s32 scaled = value * percent / 100;

    if (scaled < 1) {
        scaled = 1;
    } else if (scaled > max) {
        scaled = max;
    }
    return scaled;
}

/* 0x02031DCC the same with the rates of a degeneration, less 10 percent for every stage more than one, and with its bonus for the
 * aptitude. */
s32 Digimon_ChangeDown(DigimonData *digimon, s32 species, s16 *newTrait)
{
    s32 fromRank;
    s32 toRank;
    Species *base;
    DigimonData *next;
    s32 to;
    s32 from;
    const GrowthRate *growth;
    s32 row;
    s32 bonus;
    s32 aptitude;
    s32 i;

    from = (u8)Species_GetStage(digimon->species);
    to = (u8)Species_GetStage(species);
    fromRank = Stage_GetRank(from);
    toRank = Stage_GetRank(to);
    *newTrait = NO_TRAIT;
    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return 0;
    }

    Bag_TakeOffEquip(digimon->id, 2);
    Bag_TakeOffEquip(digimon->id, 1);
    Bag_TakeOffEquip(digimon->id, 0);
    EvoLine_Init(&digimon->line, species);
    base = Species_GetRecord(species);
    next = Video_AllocForFrame(sizeof(DigimonData));
    memcpy(next, digimon, sizeof(DigimonData));
    next->species = species;
    next->family = base->family;
    next->expCurve = base->expCurve;
    next->growth = base->growth;
    next->personality = Personality_Choose(base->personalities);
    next->stage = Species_GetStage(species);
    next->traits[0] = base->traits[0];
    next->traits[1] = base->traits[1];
    next->traits[2] = base->traits[2];
    next->traits[3] = base->traits[3];
    for (i = 0; i < TRAITS_PER_DIGIMON; i++) {
        if (next->traits[i] == NO_SPECIES_TRAIT) {
            next->traits[i] = NO_TRAIT;
        }
    }
    *newTrait = base->traits[0];
    for (i = 0; i < LEARN_MOVES; i++) {
        next->moves[i] = digimon->moves[i];
    }
    for (i = LEARN_MOVES; i < MOVES_PER_DIGIMON; i++) {
        next->moves[i] = NO_MOVE;
    }
    for (i = 0; i < MOVES_PER_DIGIMON; i++) {
        next->learnedMoves[i] = NO_MOVE;
    }
    for (i = 0; i < ELEMENT_COUNT; i++) {
        next->resist[i] = base->resist[i];
    }
    next->hp = base->hp;
    next->hpMax = base->hp;
    next->mp = base->mp;
    next->mpMax = base->mp;
    next->stat[0] = base->stat[0];
    next->stat[1] = base->stat[1];
    next->stat[2] = base->stat[2];
    next->stat[3] = base->stat[3];
    next->evasion = base->evasion;
    next->aptitude = base->aptitude;
    next->stress = 0;
    next->level = base->level;

    growth = &gDegenerateRates[next->growth];
    row = Stage_GetRank(from);
    bonus = gDegenerateAptitudeBonus[row][Stage_GetRank(to)];
    next->stat[0] = ScaleStat(digimon->stat[0], growth->stat[0] - (fromRank - toRank - 1) * 10, MAX_STAT);
    next->stat[1] = ScaleStat(digimon->stat[1], growth->stat[1] - (fromRank - toRank - 1) * 10, MAX_STAT);
    next->stat[2] = ScaleStat(digimon->stat[2], growth->stat[2] - (fromRank - toRank - 1) * 10, MAX_STAT);
    next->stat[3] = ScaleStat(digimon->stat[3], growth->stat[3] - (fromRank - toRank - 1) * 10, MAX_STAT);
    next->hp = next->hpMax = ScaleStat(digimon->hpMax, growth->hp - (fromRank - toRank - 1) * 10, MAX_HP_MP);
    next->mpMax = ScaleStat(digimon->mpMax, growth->mp - (fromRank - toRank - 1) * 10, MAX_HP_MP);
    next->mp = next->mpMax;

    aptitude = digimon->aptitude;
    if (aptitude < next->aptitude) {
        next->aptitude = next->aptitude + bonus;
    } else {
        next->aptitude = aptitude + bonus;
    }
    if (next->aptitude < 1) {
        next->aptitude = 1;
    } else if (next->aptitude > MAX_LEVEL) {
        next->aptitude = MAX_LEVEL;
    }

    next->expToNextLevel = Digimon_GetLevelExp(next, next->level);
    memcpy(digimon, next, sizeof(DigimonData));
    return 0;
}

/* One value of the next function: base raised by scan * bonus thousandths of a percent, from 1 to max */
#define SCALE(dst, base, bonus, max) \
    value = scan * (bonus) + 100000; \
    value = (s16)((base) * value / 100000); \
    if (value < 1) { \
        value = 1; \
    } else if (value > (max)) { \
        value = (max); \
    } \
    dst = value;

/* 0x02032220 a new Digimon out of Scan Data: the values of its species, raised by gScanDataGrowth for each percent of Scan Data. Only
 * the first move is left. */
void Digimon_InitFromScanData(DigimonData *digimon, s32 species)
{
    const GrowthBonus *growth;
    s32 scan;
    s32 value;

    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return;
    }
    Digimon_Init(species, digimon);
    growth = &gScanDataGrowth[(s16)digimon->growth];
    scan = ScanData_Add(digimon->species, 0);
    SCALE(digimon->stat[0], digimon->stat[0], growth->stat[0], MAX_STAT)
    SCALE(digimon->stat[1], digimon->stat[1], growth->stat[1], MAX_STAT)
    SCALE(digimon->stat[2], digimon->stat[2], growth->stat[2], MAX_STAT)
    SCALE(digimon->stat[3], digimon->stat[3], growth->stat[3], MAX_STAT)
    value = scan * growth->hp + 100000;
    value = (s16)(digimon->hpMax * value / 100000);
    if (value < 1) {
        value = 1;
    } else if (value > MAX_HP_MP) {
        value = MAX_HP_MP;
    }
    digimon->hpMax = (s16)value;
    digimon->hp = (s16)value;
    SCALE(digimon->mpMax, digimon->mpMax, growth->mp, MAX_HP_MP)
    digimon->mp = digimon->mpMax;
    SCALE(digimon->aptitude, digimon->aptitude, growth->aptitude, MAX_LEVEL)
    digimon->expToNextLevel = Digimon_GetLevelExp(digimon, digimon->level);
    Digimon_AddFlags(digimon, DIGIMON_FROM_SCAN_DATA);
    Digimon_InitLineage(digimon);
    digimon->moves[1] = NO_MOVE;
    digimon->moves[2] = NO_MOVE;
    digimon->moves[3] = NO_MOVE;
}

/* 0x020324DC tests one (0 to 2) of the conditions for the change into a species. */
s32 Digimon_MeetsDigivolveCondition(DigimonData *digimon, s32 species, s32 number)
{
    s32 i;
    EvoData *evolution = Evolution_GetRecord(digimon->species);

    for (i = 0; i < NEXT_FORMS; i++) {
        if (species == evolution->to[i]) {
            if (EvoCond_Check(digimon, &evolution->toCond[i][number]) != 0) {
                return 1;
            }
        }
    }
    return 0;
}

/* 0x02032540 the species a Digimon can change into now, by chance if there are several; DIGIVOLVE_NOT_YET or DIGIVOLVE_NO_FORM. */
s32 Digimon_FindDigivolution(DigimonData *digimon)
{
    EvoData *evolution;
    s32 forms[NEXT_FORMS];
    u8 met[CONDITIONS];
    s32 count;
    s32 i;
    s32 j;

    evolution = Evolution_GetRecord(digimon->species);
    for (i = 0; i < NEXT_FORMS; i++) {
        forms[i] = SPECIES_NONE;
    }
    count = 0;
    if (evolution->to[0] == SPECIES_NONE && evolution->to[1] == SPECIES_NONE && evolution->to[2] == SPECIES_NONE) {
        return DIGIVOLVE_NO_FORM;
    }
    for (i = 0; i < NEXT_FORMS; i++) {
        if (evolution->to[i] != SPECIES_NONE) {
            for (j = 0; j < CONDITIONS; j++) {
                met[j] = 0;
                if (EvoCond_Check(digimon, &evolution->toCond[i][j]) != 0) {
                    met[j] = 1;
                }
            }
            if (met[0] != 0 && met[1] != 0 && met[2] != 0) {
                forms[count] = evolution->to[i];
                count++;
            }
        }
    }
    if (count == 0) {
        return DIGIVOLVE_NOT_YET;
    }
    if (count == 1) {
        return forms[0];
    }
    return forms[Random_Below(count * 100) / 100];
}

/* 0x020326C0 1 if a Digimon meets the condition. */
u8 EvoCond_Check(DigimonData *digimon, EvoCond *cond)
{
    s32 i;
    u32 sum;
    s32 hours;

    if (cond == 0) {
        return 0;
    }
    switch (cond->kind) {
    case EVO_NOTHING:
        return 1;
    case EVO_LEVEL:
        return digimon->level >= cond->value;
    case EVO_EXP_DRAGON:
        return digimon->exp[FAMILY_DRAGON] >= cond->value;
    case EVO_EXP_BEAST:
        return digimon->exp[FAMILY_BEAST] >= cond->value;
    case EVO_EXP_AQUAN:
        return digimon->exp[FAMILY_AQUAN] >= cond->value;
    case EVO_EXP_BIRD:
        return digimon->exp[FAMILY_BIRD] >= cond->value;
    case EVO_EXP_INSECT_PLANT:
        return digimon->exp[FAMILY_INSECT_PLANT] >= cond->value;
    case EVO_EXP_MACHINE:
        return digimon->exp[FAMILY_MACHINE] >= cond->value;
    case EVO_EXP_DARK:
        return digimon->exp[FAMILY_DARK] >= cond->value;
    case EVO_EXP_HOLY:
        return digimon->exp[FAMILY_HOLY] >= cond->value;
    case EVO_EXP_ALL:
        sum = 0;
        for (i = 0; i < FAMILY_COUNT; i++) {
            sum += digimon->exp[i];
        }
        return sum >= (u32)cond->value;
    case EVO_ATTACK:
        return digimon->stat[STAT_ATTACK] >= cond->value;
    case EVO_DEFENSE:
        return digimon->stat[STAT_DEFENSE] >= cond->value;
    case EVO_SPIRIT:
        return digimon->stat[STAT_SPIRIT] >= cond->value;
    case EVO_APTITUDE:
        return digimon->aptitude >= cond->value;
    case EVO_STRESS_A:
        return 1;
    case EVO_STRESS_B:
        return 1;
    case EVO_FRIENDSHIP:
        return digimon->friendship >= cond->value;
    case EVO_FRIENDSHIP_MAX:
        return digimon->friendship <= cond->value;
    case EVO_ITEM:
        return Bag_HasItem(cond->value) != 0;
    case EVO_OWNS_SPECIES:
        return Digimon_CountSpecies(cond->value) > 0;
    case EVO_OWNED_SPECIES:
        return Species_WasOwned(cond->value) != 0;
    case EVO_ALWAYS:
        return 1;
    case EVO_PLAY_TIME:
        PlayTime_Get(&hours, 0, 0);
        return cond->value <= hours;
    case EVO_SPEED:
        return digimon->stat[STAT_SPEED] >= cond->value;
    default:
        return 0;
    }
}

/* 0x02032A5C tests one (0 to 2) of the conditions for the change back into the form before. */
s32 Digimon_MeetsDegenerateCondition(DigimonData *digimon, s32 species, s32 number)
{
    EvoData *evolution = Evolution_GetRecord(digimon->species);
    if (evolution->from == species && EvoCond_Check(digimon, &evolution->fromCond[number]) != 0) {
        return 1;
    }
    return 0;
}

/* 0x02032AA4 the number of the record with this id, -1 if there is none. */
s32 Digimon_FindIndex(s32 id)
{
    s32 i;
    if (id == 0) {
        return -1;
    }
    for (i = 0; i < MAX_DIGIMON; i++) {
        if (id == gSaveData.digimon[i].id) {
            return i;
        }
    }
    return -1;
}

/* 0x02032AE4 the DigimonData with this id, 0 if there is none. */
void *Digimon_Find(s32 id)
{
    s32 i;

    if (id == ID_EXTRA_DIGIMON) {
        return gExtraDigimon;
    }
    if (id == 0) {
        return 0;
    }
    for (i = 0; i < MAX_DIGIMON; i++) {
        if (id == gSaveData.digimon[i].id) {
            return &gSaveData.digimon[i];
        }
    }
    return 0;
}

/* 0x02032B4C the DigimonData by its place in the save; its id is 0 if the place is free. */
void *Digimon_GetByIndex(s32 index)
{
    if (index < 0) {
        return 0;
    }
    if (index >= MAX_DIGIMON) {
        return 0;
    }
    return &gSaveData.digimon[index];
}

/* 0x02032B74 the first free place for a Digimon, -1 if there is none. */
s32 Digimon_FindFree(void)
{
    s32 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (gSaveData.digimon[i].id == 0) {
            return i;
        }
    }
    return -1;
}

/* ---- the data files ----
 * Species_, Enemy_, Equip_ and Evolution_GetRecord read the file with the record if it is not the last one. What they answer is lost
 * when a record of another file is asked for. */

/* 0x02032BA4 */
void *Species_GetRecord(s32 species)
{
    char digits[12];
    char path[24];
    s32 file = species / RECORDS_PER_FILE;
    s32 record = species % RECORDS_PER_FILE;

    if (file != gSpeciesFileId) {
        OS_SPrintf(digits, "%d", file);
        String_Join(path, "/dat/dm/", digits);
        if (File_Read(path, gSpeciesFile) == 0) {
            OS_Terminate();
        }
        gSpeciesFileId = file;
    }
    return (Species *)((u8 *)gSpeciesFile + gSpeciesFile[record]);
}

/* 0x02032C38 */
void *Enemy_GetRecord(s32 enemy)
{
    char digits[12];
    char path[24];
    s32 file = enemy / RECORDS_PER_FILE;
    s32 record = enemy % RECORDS_PER_FILE;

    if (file != gEnemyFileId) {
        OS_SPrintf(digits, "%d", file);
        String_Join(path, "/dat/en/", digits);
        if (File_Read(path, gEnemyFile) == 0) {
            OS_Terminate();
        }
        gEnemyFileId = file;
    }
    return (u8 *)gEnemyFile + gEnemyFile[record];
}

/* 0x02032CCC 0 if the item is no equipment. */
void *Equip_GetRecord(u32 item)
{
    char digits[12];
    char path[24];
    s32 number;
    s32 file;
    s32 record;

    if (item < FIRST_EQUIP_ID || item >= FIRST_KEY_ITEM_ID) {
        return 0;
    }
    number = item - FIRST_EQUIP_ID;
    file = number / RECORDS_PER_FILE;
    record = number % RECORDS_PER_FILE;
    if (file != gEquipFileId) {
        OS_SPrintf(digits, "%d", file);
        String_Join(path, "/dat/eq/", digits);
        if (File_Read(path, gEquipFile) == 0) {
            OS_Terminate();
        }
        gEquipFileId = file;
    }
    return (u8 *)gEquipFile + gEquipFile[record];
}

/* 0x02032D88 the ItemRow of an item, 0 if it is equipment, a key item or nothing. */
void *Item_GetRecord(u16 item)
{
    if (item < FIRST_ITEM_ID || item >= FIRST_EQUIP_ID) {
        return 0;
    }
    return (void *)&gItems[item - FIRST_ITEM_ID];
}

/* 0x02032DB8 */
void *Evolution_GetRecord(s32 species)
{
    char digits[12];
    char path[24];
    s32 file = species / RECORDS_PER_FILE;
    s32 record = species % RECORDS_PER_FILE;

    if (file != gEvolutionFileId) {
        OS_SPrintf(digits, "%d", file);
        String_Join(path, "/dat/sk/", digits);
        if (File_Read(path, gEvolutionFile) == 0) {
            OS_Terminate();
        }
        gEvolutionFileId = file;
    }
    return (EvoData *)((u8 *)gEvolutionFile + gEvolutionFile[record]);
}

/* 0x02032E4C the MoveRow of a move, 0 if there is none. */
void *Move_GetRecord(u16 move)
{
    if (move >= MOVE_COUNT) {
        return 0;
    }
    return (void *)&gMoves[move];
}

/* 0x02032E70 the row of gTraits, 0 if there is none. */
void *Trait_GetRecord(u16 trait)
{
    if (trait >= TRAIT_COUNT) {
        return 0;
    }
    return (void *)&gTraits[trait];
}

/* 0x02032E88 the species in the order of the gallery. */
void *Species_GetList(void)
{
    return (void *)gSpeciesList;
}

/* 0x02032E94 */
s32 Species_GetListCount(void)
{
    return Species_GetListSize();
}

/* ---- the party: its places ---- */

/* 0x02032EA0 the ten ids of the party. */
void *Party_GetIds(void)
{
    return gSaveData.party;
}

/* 0x02032EAC id of the first, second or third (0 to 2) active Digimon, counting only used places; 0 if there are fewer. */
u32 Party_GetActive(s32 number)
{
    s32 i;
    s32 count;

    if (number > 2) {
        return 0;
    }
    for (i = 0, count = 0; i < PARTY_ACTIVE; i++) {
        u32 id = gSaveData.party[i];
        if (id != 0) {
            if (number == count) {
                return id;
            }
            count++;
        }
    }
    return 0;
}

/* 0x02032EFC the same for the reserve. */
u32 Party_GetReserve(s32 number)
{
    s32 i;
    s32 count;

    if (number > 2) {
        return 0;
    }
    for (i = PARTY_ACTIVE, count = 0; i < PARTY_RESERVE_END; i++) {
        u32 id = gSaveData.party[i];
        if (id != 0) {
            if (number == count) {
                return id;
            }
            count++;
        }
    }
    return 0;
}

/* 0x02032F4C copies ten ids into the party. */
void Party_SetAll(const s32 *ids)
{
    s32 i;

    for (i = 0; i < PARTY_SIZE; i++) {
        gSaveData.party[i] = ids[i];
    }
}

/* 0x02032F74 the first free place: an active one while fewer than three are active, else one of the reserve; -1 if there
 * is none. */
s32 Party_FindFree(void)
{
    s32 i;
    s32 active;

    active = i = 0;
    for (; i < PARTY_ACTIVE; i++) {
        if (gSaveData.party[i] != 0) {
            active++;
        }
    }
    if (active >= 3) {
        for (; i < PARTY_RESERVE_END; i++) {
            if (gSaveData.party[i] == 0) {
                return i;
            }
        }
    } else {
        for (i = 0; i < PARTY_ACTIVE; i++) {
            if (gSaveData.party[i] == 0) {
                return i;
            }
        }
    }
    return -1;
}

/* 0x02033000 answers the place the Digimon got, -1 if the party is full. */
s32 Party_Add(s32 id)
{
    s32 place = Party_FindFree();

    if (place == -1) {
        return -1;
    }
    gSaveData.party[place] = id;
    return place;
}

/* 0x02033028 */
void Party_Swap(s32 placeA, s32 placeB)
{
    s32 idA;
    s32 idB;

    if (placeA < 0 || placeA > PARTY_RESERVE_END - 1 || placeB < 0 || placeB > PARTY_RESERVE_END - 1) {
        return;
    }
    idA = gSaveData.party[placeA];
    idB = gSaveData.party[placeB];
    gSaveData.party[placeA] = idB;
    gSaveData.party[placeB] = idA;
}

/* ---- species the player had or has seen ---- */

/* 0x02033064 number of species of the gallery that the player had at some time. */
s16 Species_CountOwned(void)
{
    s32 i;
    s32 count;

    count = 0;
    for (i = SPECIES_FIRST; i < SPECIES_END; i++) {
        Species *species = Species_GetRecord(i);
        if (species->level != 0 && species->inGallery != 0) {
            count += Species_WasOwned(i);
        }
    }
    return count;
}

/* 0x020330B8 the player has got a Digimon of the species. */
void Species_SetOwned(s32 species)
{
    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return;
    }
    Flag_Set(species + FLAG_SPECIES_OWNED);
    Species_Register(species);
}

/* 0x020330F0 */
s32 Species_WasOwned(s32 species)
{
    if (species >= SPECIES_FIRST && species < SPECIES_END) {
        return Flag_Test(species + FLAG_SPECIES_OWNED);
    }
    return 0;
}

/* 0x02033124 number of species in the gallery. */
s16 Species_CountRegistered(void)
{
    s32 i;
    s32 count;

    for (i = SPECIES_FIRST, count = 0; i < SPECIES_END; i++) {
        count += Species_IsRegistered(i);
    }
    return count;
}

/* 0x0203315C puts a species into the gallery, if it belongs there, and sets the flags for a gallery with 396 and 397 species. */
void Species_Register(s32 species)
{
    if (species >= SPECIES_FIRST && species < SPECIES_END) {
        if (((Species *)Species_GetRecord(species))->inGallery != 0) {
            Flag_Set(species + FLAG_SPECIES_REGISTERED);
        }
    }
    if (Species_CountRegistered() == 396) {
        Flag_Set(FLAG_GALLERY_396);
    }
    if (Species_CountRegistered() == 397) {
        Flag_Set(FLAG_GALLERY_397);
    }
}

/* 0x020331D4 */
s32 Species_IsRegistered(s32 species)
{
    if (species >= SPECIES_FIRST && species < SPECIES_END) {
        return Flag_Test(species + FLAG_SPECIES_REGISTERED);
    }
    return 0;
}

/* 0x02033208 the first Digimon of the species came from a friend. To be called before Species_SetOwned. */
void Species_SetGotFromFriend(s32 species)
{
    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return;
    }
    if (Species_WasOwned(species) != 0) {
        return;
    }
    Flag_Set(species + FLAG_SPECIES_FROM_FRIEND);
}

/* 0x02033244 */
s32 Species_WasGotFromFriend(s32 species)
{
    return Flag_Test(species + FLAG_SPECIES_FROM_FRIEND);
}

/* 0x02033258 */
u8 TamerRank_Get(void)
{
    return gSaveData.tamerRank;
}

/* 0x02033268 one rank higher. */
void TamerRank_Raise(void)
{
    switch (gSaveData.tamerRank) {
    case TAMER_NORMAL:
        gSaveData.tamerRank = TAMER_BRONZE;
        break;
    case TAMER_BRONZE:
        gSaveData.tamerRank = TAMER_SILVER;
        break;
    case TAMER_SILVER:
        gSaveData.tamerRank = TAMER_GOLD;
        break;
    case TAMER_GOLD:
        gSaveData.tamerRank = TAMER_PLATINUM;
        break;
    case TAMER_PLATINUM:
        gSaveData.tamerRank = TAMER_LEGEND;
        break;
    case TAMER_LEGEND:
        break;
    }
}

/* ---- icons ----
 * spriteId: a sprite that shall become the icon, NEW_SPRITE = make a new one. All answer the number of the sprite, -1 if there is no
 * such icon. */

/* 0x020332D4 */
s32 Element_CreateIconMain(u32 element, s16 x, s16 y, u16 palette, u16 spriteId)
{
    s32 id;

    if (element >= ELEMENT_COUNT) {
        return -1;
    }
    if (spriteId == NEW_SPRITE) {
        id = Sprite_CreateMain(gElementIcons[element], x, y, palette, 0);
    } else {
        Sprite_CreateAtMain(gElementIcons[element], x, y, palette, 0, spriteId);
        id = spriteId;
    }
    return id;
}

/* 0x0203334C */
s32 Element_CreateIconSub(u32 element, s16 x, s16 y, u16 palette, u16 spriteId)
{
    s32 id;

    if (element >= ELEMENT_COUNT) {
        return -1;
    }
    if (spriteId == NEW_SPRITE) {
        id = Sprite_CreateSub(gElementIcons[element], x, y, palette, 0);
    } else {
        Sprite_CreateAtSub(gElementIcons[element], x, y, palette, 0, spriteId);
        id = spriteId;
    }
    return id;
}

/* 0x020333C4 */
s32 Family_CreateIconMain(u16 family, s32 x, s32 y, u16 palette, u16 spriteId)
{
    s32 id;

    if (family >= FAMILY_COUNT) {
        return -1;
    }
    id = spriteId;
    if (id == NEW_SPRITE) {
        id = Sprite_CreateMain(IMAGE_FAMILY_ICON, x, y, palette, 0);
    } else {
        Sprite_CreateAtMain(IMAGE_FAMILY_ICON, x, y, palette, 0, id);
    }
    Sprite_SetAnimMain(id, gFamilyIconAnims[family], ANIM_FOREVER);
    return id;
}

/* 0x02033448 */
s32 Family_CreateIconSub(u16 family, s32 x, s32 y, s32 palette, u16 spriteId)
{
    s32 id;

    if (family >= FAMILY_COUNT) {
        return -1;
    }
    id = spriteId;
    if (id == NEW_SPRITE) {
        id = Sprite_CreateSub(IMAGE_FAMILY_ICON, x, y, palette, 0);
    } else {
        Sprite_CreateAtSub(IMAGE_FAMILY_ICON, x, y, palette, 0, id);
    }
    Sprite_SetAnimSub(id, gFamilyIconAnims[family], ANIM_FOREVER);
    return id;
}

/* 0x020334CC shows another family in an icon that is there. */
void Family_SetIconMain(u32 family, u16 spriteId)
{
    if (family >= FAMILY_COUNT) {
        return;
    }
    Sprite_SetAnimMain(spriteId, gFamilyIconAnims[family], ANIM_FOREVER);
}

/* 0x020334F8 */
void Family_SetIconSub(u32 family, u16 spriteId)
{
    if (family >= FAMILY_COUNT) {
        return;
    }
    Sprite_SetAnimSub(spriteId, gFamilyIconAnims[family], ANIM_FOREVER);
}

/* 0x02033524 the icon for the stage of a species. */
s32 Stage_CreateIconMain(s32 species, s32 x, s32 y, u16 palette, u16 spriteId)
{
    s32 id;
    s32 stage;

    stage = Species_GetIconStage(species);
    id = spriteId;
    if (id == NEW_SPRITE) {
        id = Sprite_CreateMain(IMAGE_FAMILY_ICON, x, y, palette, 0);
    } else {
        Sprite_CreateAtMain(IMAGE_FAMILY_ICON, x, y, palette, 0, id);
    }
    Sprite_SetAnimMain(id, gStageIconAnims[stage], ANIM_FOREVER);
    return id;
}

/* 0x020335C0 */
s32 Stage_CreateIconSub(s32 species, s32 x, s32 y, u16 palette, u16 spriteId)
{
    s32 id;
    s32 stage;

    stage = Species_GetIconStage(species);
    id = spriteId;
    if (id == NEW_SPRITE) {
        id = Sprite_CreateSub(IMAGE_FAMILY_ICON, x, y, palette, 0);
    } else {
        Sprite_CreateAtSub(IMAGE_FAMILY_ICON, x, y, palette, 0, id);
    }
    Sprite_SetAnimSub(id, gStageIconAnims[stage], ANIM_FOREVER);
    return id;
}

/* 0x0203365C */
void Stage_SetIconMain(s32 species, u16 spriteId)
{
    s32 stage;

    stage = Species_GetIconStage(species);
    Sprite_SetAnimMain(spriteId, gStageIconAnims[stage], ANIM_FOREVER);
}

/* 0x02033688 */
void Stage_SetIconSub(s32 species, u16 spriteId)
{
    s32 stage;

    stage = Species_GetIconStage(species);
    Sprite_SetAnimSub(spriteId, gStageIconAnims[stage], ANIM_FOREVER);
}

/* 0x020336B4 the icon for the family that can wear a piece of equipment. */
s32 Equip_CreateFamilyIconMain(u32 family, s16 x, s16 y, u16 palette, u16 spriteId)
{
    s32 id = spriteId;
    if (family >= EQUIP_ICON_ANY_FAMILY) {
        family = EQUIP_ICON_ANY_FAMILY;
    }
    if (id == NEW_SPRITE) {
        id = Sprite_CreateMain(gEquipFamilyIcons[family], x, y, palette, 0);
    } else {
        Sprite_CreateAtMain(gEquipFamilyIcons[family], x, y, palette, 0, id);
    }
    return id;
}

/* 0x02033724 */
s32 Equip_CreateFamilyIconSub(u32 family, s16 x, s16 y, u16 palette, u16 spriteId)
{
    s32 id = spriteId;
    if (family >= EQUIP_ICON_ANY_FAMILY) {
        family = EQUIP_ICON_ANY_FAMILY;
    }
    if (id == NEW_SPRITE) {
        id = Sprite_CreateSub(gEquipFamilyIcons[family], x, y, palette, 0);
    } else {
        Sprite_CreateAtSub(gEquipFamilyIcons[family], x, y, palette, 0, id);
    }
    return id;
}

/* 0x02033794 shows another family at the place of an icon that is there. The sprite is read by offset: x at 2, y at 6, palette at
 * 0x28. */
void Equip_SetFamilyIconMain(u32 family, u16 spriteId)
{
    u8 *sprite = Sprite_GetMain(spriteId);

    if (family >= EQUIP_ICON_ANY_FAMILY) {
        family = EQUIP_ICON_ANY_FAMILY;
    }
    Sprite_CreateAtMain(gEquipFamilyIcons[family], *(s16 *)(sprite + 2), *(s16 *)(sprite + 6), sprite[0x28], 0, spriteId);
}

/* 0x020337E8 */
void Equip_SetFamilyIconSub(u32 family, u16 spriteId)
{
    u8 *sprite = Sprite_GetSub(spriteId);

    if (family >= EQUIP_ICON_ANY_FAMILY) {
        family = EQUIP_ICON_ANY_FAMILY;
    }
    Sprite_CreateAtSub(gEquipFamilyIcons[family], *(s16 *)(sprite + 2), *(s16 *)(sprite + 6), sprite[0x28], 0, spriteId);
}

/* ---- what the player has reached ---- */

/* 0x0203383C Digimon_ChangeValue keeps the friendship in its limits. Answers the new one. */
s16 Digimon_AddFriendship(s32 id, s32 add)
{
    DigimonData *digimon = Digimon_Find(id);

    Digimon_ChangeValue(VALUE_FRIENDSHIP, digimon, add, -1, 0, 0);
    return digimon->friendship;
}

/* 0x0203387C */
s32 Digimon_LowerFriendship(s32 id, s32 less)
{
    DigimonData *digimon = Digimon_Find(id);

    Digimon_ChangeValue(VALUE_FRIENDSHIP, digimon, (s16)-less, -1, 0, 0);
    return digimon->friendship;
}

/* 0x020338C4 0 to 999999; answers the new number. */
s32 TamerPoints_Add(s32 add)
{
    gSaveData.tamerPoints += add;
    if (gSaveData.tamerPoints > MAX_TAMER_POINTS) {
        gSaveData.tamerPoints = MAX_TAMER_POINTS;
    }
    if (gSaveData.tamerPoints < 0) {
        gSaveData.tamerPoints = 0;
    }
    return gSaveData.tamerPoints;
}

/* 0x02033908 */
s32 TamerPoints_Get(void)
{
    return gSaveData.tamerPoints;
}

/* 0x02033918 adds money, or takes it with a negative number. The sum has no sign: with too little money it becomes MAX_MONEY, so the
 * caller must look first. */
u32 Money_Add(s32 add)
{
    gSaveData.money += add;
    if ((u32)gSaveData.money > MAX_MONEY) {
        gSaveData.money = MAX_MONEY;
    }
    return gSaveData.money;
}

/* 0x02033948 */
s32 Money_Get(void)
{
    return gSaveData.money;
}

/* 0x02033958 the number of the farm training round, 0 to 999. */
s32 TrainingRound_Set(s16 round)
{
    gSaveData.trainingRound = round;
    if (gSaveData.trainingRound < 0) {
        gSaveData.trainingRound = 0;
    } else if (gSaveData.trainingRound > MAX_COUNTER) {
        gSaveData.trainingRound = MAX_COUNTER;
    }
    return gSaveData.trainingRound;
}

/* 0x02033994 goes on to another round, in which the farm Digimon can talk about everything again. */
s32 TrainingRound_Add(s16 add)
{
    gSaveData.trainingRound += add;
    if (gSaveData.trainingRound < 0) {
        gSaveData.trainingRound = 0;
    } else if (gSaveData.trainingRound > MAX_COUNTER) {
        gSaveData.trainingRound = MAX_COUNTER;
    }
    Digimon_ClearFarmEventsOfAll(FARM_TALKS_AGAIN);
    return gSaveData.trainingRound;
}

/* 0x020339E4 which of the two heroes the player is. */
void Player_SetHero(s32 second)
{
    if (second != 0) {
        Flag_Set(FLAG_SECOND_HERO);
    } else {
        Flag_Clear(FLAG_SECOND_HERO);
    }
}

/* ---- the three counters of a species ----
 * 0 to MAX_COUNTER; adding 0 only reads them. A species that is not in the gallery counts for the one there that looks the same. */

/* 0x02033A08 */
s32 SpeciesCount_AddMet(s32 species, s32 add)
{
    SpeciesCount *counts;
    s16 value;

    if (((Species *)Species_GetRecord(species))->inGallery == 0) {
        species = Species_FindByCharacter(Species_GetCharacter(species));
    }
    counts = SpeciesCount_Get(species);
    value = counts->met + add;
    if (value > MAX_COUNTER) {
        value = MAX_COUNTER;
    } else if (value < 0) {
        value = 0;
    }
    counts->met = value;
    return counts->met;
}

/* 0x02033A94 */
s32 SpeciesCount_AddDefeated(s32 species, s32 add)
{
    SpeciesCount *counts;
    s16 value;

    if (((Species *)Species_GetRecord(species))->inGallery == 0) {
        species = Species_FindByCharacter(Species_GetCharacter(species));
    }
    counts = SpeciesCount_Get(species);
    value = counts->defeated + add;
    if (value > MAX_COUNTER) {
        value = MAX_COUNTER;
    }
    if (value < 0) {
        value = 0;
    }
    counts->defeated = value;
    return counts->defeated;
}

/* 0x02033B1C the defeated of all species. */
s32 SpeciesCount_SumDefeated(void)
{
    s32 i;
    s32 sum;

    sum = 0;
    for (i = SPECIES_FIRST; i < SPECIES_END; i++) {
        Species *species = Species_GetRecord(i);
        if (species->inGallery != 0) {
            sum += SpeciesCount_AddDefeated(i, 0);
        }
    }
    if (sum > MAX_DEFEATED_SUM) {
        sum = MAX_DEFEATED_SUM;
    } else if (sum < 0) {
        sum = 0;
    }
    return sum;
}

/* 0x02033B88 Scan Data in percent. From SCAN_DATA_FULL on the species counts as owned. Nothing for species that are not in the
 * gallery. */
s32 ScanData_Add(s32 species, s32 add)
{
    SpeciesCount *counts;
    s16 value;

    if (((Species *)Species_GetRecord(species))->inGallery == 0) {
        return 0;
    }
    counts = SpeciesCount_Get(species);
    value = counts->scanData + add;
    if (value > MAX_COUNTER) {
        value = MAX_COUNTER;
    } else if (value < 0) {
        value = 0;
    }
    if (value >= SCAN_DATA_FULL) {
        Species_SetOwned(species);
    }
    counts->scanData = value;
    return counts->scanData;
}

/* 0x02033C1C */
u32 ScanData_Get(s32 species)
{
    return ((SpeciesCount *)SpeciesCount_Get(species))->scanData;
}

/* 0x02033C34 the SpeciesCount of a species, the unused first one for other numbers. */
void *SpeciesCount_Get(s32 species)
{
    if (species < SPECIES_FIRST || species >= SPECIES_END) {
        return &gSaveData.speciesCounts[0];
    }
    return &gSaveData.speciesCounts[species];
}

/* ---- records, and the Digimon of a quest ---- */

/* 0x02033C64 keeps the highest damage. */
s32 Record_UpdateDamage(long damage)
{
    if (gSaveData.highestDamage < damage) {
        gSaveData.highestDamage = damage;
    }
    if (gSaveData.highestDamage > MAX_DAMAGE_RECORD) {
        gSaveData.highestDamage = MAX_DAMAGE_RECORD;
    } else if (gSaveData.highestDamage < 0) {
        gSaveData.highestDamage = 0;
    }
    return gSaveData.highestDamage;
}

/* 0x02033CAC fills HP and MP of all active and reserve Digimon. */
void Party_HealAll(void)
{
    s32 i;

    for (i = 0; i < 3; i++) {
        Digimon_Heal(Party_GetActive(i));
        Digimon_Heal(Party_GetReserve(i));
    }
}

/* 0x02033CDC */
void Digimon_Heal(s32 id)
{
    DigimonData *digimon;

    if (id == 0) {
        return;
    }
    if (id == -1) {
        return;
    }
    digimon = Digimon_Find(id);
    if (digimon == NULL) {
        return;
    }
    digimon->hp = digimon->hpMax;
    digimon->mp = digimon->mpMax;
}

/* 0x02033D10 keeps the highest level of the Digimon; guests do not count. */
void Record_UpdateLevel(void)
{
    s32 i;

    for (i = 0; i < MAX_DIGIMON; i++) {
        DigimonData *digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0 && (digimon->flags & DIGIMON_GUEST) == 0) {
            if (gSaveData.highestLevel < digimon->level) {
                gSaveData.highestLevel = digimon->level;
            }
        }
    }
}

/* 0x02033D64 */
s32 Record_GetLevel(void)
{
    return gSaveData.highestLevel;
}

/* 0x02033D74 keeps the largest number of Digimon the player had at one time. */
void Record_UpdateOwned(void)
{
    s32 i;
    s32 count;
    count = 0;
    for (i = 0; i < MAX_DIGIMON; i++) {
        DigimonData *digimon = Digimon_GetByIndex(i);
        if (digimon->id != 0) {
            count++;
        }
    }
    if (gSaveData.mostDigimon < count) {
        gSaveData.mostDigimon = count;
    }
}

/* 0x02033DB8 the Digimon that has asked for the running quest (Quest_Begin). */
void QuestClient_Set(s32 id)
{
    gSaveData.questClientId = id;
}

/* 0x02033DC8 */
void QuestClient_Clear(void)
{
    gSaveData.questClientId = 0;
}

/* 0x02033DDC */
s32 QuestClient_Get(void)
{
    return gSaveData.questClientId;
}

/* ---- play time, in steps of 1/64 second ---- */

/* 0x02033DEC makes the task once; it does not count yet. */
void PlayTime_StartTask(void)
{
    TimerTask *task;

    if (gPlayTimeTaskId != 0) {
        return;
    }
    task = Task_Create(PlayTime_Task, 296);
    task->state = TIMER_START;
    task->unused = 0;
    gPlayTimeTaskId = Task_GetId(task);
}

/* 0x02033E30 the task: counts one step in every frame, up to 999:59:59. Every frame it also clears FLAG_EVENT_NEEDS_BOX, except while
 * an event of the farm plays or the areas are off. */
void PlayTime_Task(void)
{
    TimerTask *task = Task_GetCurrent();

    switch (task->state) {
    case TIMER_START:
        task->state = TIMER_WAITING;
        break;
    case TIMER_COUNTING:
        gSaveData.playTime++;
        if (gSaveData.playTime > MAX_PLAY_TIME) {
            gSaveData.playTime = MAX_PLAY_TIME;
        }
        break;
    case TIMER_WAITING:
        break;
    }
    if (Flag_Test(FLAG_FARM_EVENT_PLAYS) != 0 || Flag_Test(FLAG_AREAS_OFF) != 0) {
        return;
    }
    Flag_Clear(FLAG_EVENT_NEEDS_BOX);
}

/* 0x02033EBC */
void PlayTime_Set(s32 hours, s32 minutes, s32 seconds)
{
    if (hours > MAX_HOURS) {
        hours = MAX_HOURS;
    }
    if (minutes > 59) {
        minutes = 59;
    }
    if (seconds > 59) {
        seconds = 59;
    }
    gSaveData.playTime = hours * PLAY_TIME_HOUR + minutes * PLAY_TIME_MINUTE + seconds * PLAY_TIME_SECOND;
}

/* 0x02033F00 answers the play time in steps; hours, minutes and seconds can be 0. */
s32 PlayTime_Get(s32 *hours, s32 *minutes, s32 *seconds)
{
    s32 time = gSaveData.playTime;

    if (seconds != 0) {
        *seconds = (time % PLAY_TIME_MINUTE) / PLAY_TIME_SECOND;
    }
    if (minutes != 0) {
        *minutes = (time % PLAY_TIME_HOUR) / PLAY_TIME_MINUTE;
    }
    if (hours != 0) {
        *hours = time / PLAY_TIME_HOUR;
    }
    return time;
}

/* 0x02033FB8 the same for any time. */
void PlayTime_Split(u32 time, u32 *hours, u32 *minutes, u32 *seconds)
{
    if (seconds != 0) {
        *seconds = (time % PLAY_TIME_MINUTE) / PLAY_TIME_SECOND;
    }
    if (minutes != 0) {
        *minutes = (time % PLAY_TIME_HOUR) / PLAY_TIME_MINUTE;
    }
    if (hours != 0) {
        *hours = time / PLAY_TIME_HOUR;
    }
}

/* 0x02034038 */
void PlayTime_StartCounting(void)
{
    TimerTask *task;

    if (gPlayTimeTaskId == 0) {
        return;
    }
    task = Task_GetById(gPlayTimeTaskId);
    task->state = TIMER_COUNTING;
}

/* ---- Digimon and other players ---- */

/* 0x02034060 the first four flags of a Digimon and whether it is in the party. Without a Digimon it sets DIGIMON_STATE_NONE, but reads
 * through the empty pointer all the same. */
u16 Digimon_GetStateBits(DigimonData *digimon)
{
    u16 bits = 0;
    u16 flags;

    if (digimon == 0) {
        bits |= DIGIMON_STATE_NONE;
    }
    flags = digimon->flags;
    if (flags & DIGIMON_GUEST) {
        bits |= DIGIMON_GUEST;
    }
    if (flags & DIGIMON_AWAY) {
        bits |= DIGIMON_AWAY;
    }
    if (flags & DIGIMON_QUEST_CLIENT) {
        bits |= DIGIMON_QUEST_CLIENT;
    }
    if (flags & DIGIMON_MATCHING_EGG) {
        bits |= DIGIMON_MATCHING_EGG;
    }
    if (Party_Find(digimon->id) >= 0) {
        bits |= DIGIMON_STATE_IN_PARTY;
    }
    return bits;
}

/* 0x020340E0 number of guests here and own Digimon away. */
s32 Digimon_CountInWirelessTraining(void)
{
    s32 count = 0;
    s32 i;
    DigimonData *digimon = gSaveData.digimon;

    for (i = 0; i < MAX_DIGIMON; i++) {
        if (digimon->id != 0 && digimon->id != -1) {
            if ((digimon->flags & DIGIMON_GUEST) != 0 || (digimon->flags & DIGIMON_AWAY) != 0) {
                count++;
            }
        }
        digimon++;
    }
    return count;
}

/* 0x02034134 answers the new number, at most MAX_COUNTER. */
u16 WirelessRecord_AddWins(s16 add)
{
    u16 *record = gSaveData.wirelessRecord;

    record[WIRELESS_WINS] += add;
    if (record[WIRELESS_WINS] > MAX_COUNTER) {
        record[WIRELESS_WINS] = MAX_COUNTER;
    }
    return record[WIRELESS_WINS];
}

/* 0x02034164 */
u16 WirelessRecord_AddLosses(s16 add)
{
    u16 *record = gSaveData.wirelessRecord;

    record[WIRELESS_LOSSES] += add;
    if (record[WIRELESS_LOSSES] > MAX_COUNTER) {
        record[WIRELESS_LOSSES] = MAX_COUNTER;
    }
    return record[WIRELESS_LOSSES];
}

/* ---- ancestors and owners ---- */

/* 0x02034194 */
void Digimon_InitLineage(DigimonData *digimon)
{
    Lineage_Init(&digimon->lineage);
}

/* 0x020341A4 no ancestors; the owner is the player. */
void Lineage_Init(Lineage *lineage)
{
    lineage->ancestors[0].species = SPECIES_NONE;
    lineage->ancestors[0].name[0] = NAME_BYTES_END;
    lineage->ancestors[1].species = SPECIES_NONE;
    lineage->ancestors[1].name[0] = NAME_BYTES_END;
    lineage->ancestors[2].species = SPECIES_NONE;
    lineage->ancestors[2].name[0] = NAME_BYTES_END;
    lineage->ancestors[3].species = SPECIES_NONE;
    lineage->ancestors[3].name[0] = NAME_BYTES_END;
    lineage->ancestors[4].species = SPECIES_NONE;
    lineage->ancestors[4].name[0] = NAME_BYTES_END;
    lineage->ancestors[5].species = SPECIES_NONE;
    lineage->ancestors[5].name[0] = NAME_BYTES_END;
    Name_ToBytes(lineage->owner, (u16 *)gSaveData.name);
}

/* 0x020341F4 takes two parents with the names of their owners, and the parents of these, into the lineage of a Digimon. */
void Lineage_SetParents(void *digimon, const void *parentA, u16 *nameA, const void *parentB, u16 *nameB)
{
    DigimonData *child = digimon;
    const DigimonData *a = parentA;
    const DigimonData *b = parentB;

    child->lineage.ancestors[0].species = a->species;
    Name_ToBytes(child->lineage.ancestors[0].name, nameA);
    child->lineage.ancestors[1].species = b->species;
    Name_ToBytes(child->lineage.ancestors[1].name, nameB);
    child->lineage.ancestors[2] = a->lineage.ancestors[0];
    child->lineage.ancestors[3] = a->lineage.ancestors[1];
    child->lineage.ancestors[4] = b->lineage.ancestors[0];
    child->lineage.ancestors[5] = b->lineage.ancestors[1];
    Name_ToBytes(child->lineage.owner, (u16 *)gSaveData.name);
}

/* 0x020342DC */
Lineage *Digimon_GetLineage(DigimonData *digimon)
{
    return &digimon->lineage;
}

/* 0x020342E4 copies a name from halfwords, as texts have them, to bytes; the end LETTER_END becomes NAME_BYTES_END. */
void Name_ToBytes(u8 *dst, u16 *src)
{
    s32 i;

    for (i = 0;; i++) {
        dst[i] = src[i];
        if (src[i] == LETTER_END) {
            return;
        }
    }
}

/* 0x02034314 the way back. */
void Name_FromBytes(u16 *dst, const u8 *src)
{
    u32 i;

    for (i = 0;; i++) {
        dst[i] = src[i];
        if (src[i] == NAME_BYTES_END) {
            dst[i] = LETTER_END;
            return;
        }
    }
}

/* 0x02034348 makes the player the owner and puts a fixed text in place of the owners of all ancestors. */
void Lineage_ReplaceNames(Lineage *lineage)
{
    u16 *name;

    if (lineage == 0) {
        return;
    }
    Name_ToBytes(lineage->owner, (u16 *)gSaveData.name);
    name = Wireless_GetText(WIRELESS_TEXT_OWNER);
    if (lineage->ancestors[1].species != SPECIES_NONE) {
        Name_ToBytes(lineage->ancestors[1].name, name);
    }
    if (lineage->ancestors[0].species != SPECIES_NONE) {
        Name_ToBytes(lineage->ancestors[0].name, name);
    }
    if (lineage->ancestors[5].species != SPECIES_NONE) {
        Name_ToBytes(lineage->ancestors[5].name, name);
    }
    if (lineage->ancestors[4].species != SPECIES_NONE) {
        Name_ToBytes(lineage->ancestors[4].name, name);
    }
    if (lineage->ancestors[3].species != SPECIES_NONE) {
        Name_ToBytes(lineage->ancestors[3].name, name);
    }
    if (lineage->ancestors[2].species != SPECIES_NONE) {
        Name_ToBytes(lineage->ancestors[2].name, name);
    }
}

/* 0x0203441C name of the place a map belongs to; only for the maps of gMapPlaceNames. */
u16 *Place_GetNameOfMap(s32 map)
{
    return Place_GetName(gMapPlaceNames[map - FIRST_MAP_WITH_PLACE]);
}
