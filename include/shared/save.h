/* Reading and changing the save data: Digimon, party, flags, records; writing it to the backup memory. */
#ifndef SHARED_SAVE_H
#define SHARED_SAVE_H
#include "types.h"
#include "shared/save_data.h"

struct DigimonData;
struct SaveData;

/* ---- constants ---- */

/* Flags of the save data (Flag_Set, Flag_Clear, Flag_Test), first those that belong to the story as a whole. To a FLAG_SPECIES_... the
 * number of the species is added */
enum {
    FLAG_SPECIES_FROM_FRIEND = 0x59b,   /* first came from a friend; the gallery shows Tamer Friend */
    FLAG_SPECIES_OWNED = 0x78f,
    FLAG_SPECIES_REGISTERED = 0x983,    /* in the gallery */
    FLAG_SECOND_HERO = 0xbbf,           /* which of the two heroes the player is */
    FLAG_GALLERY_396 = 0xd59,           /* 396 species registered */
    FLAG_GALLERY_397 = 0xd58,           /* all 397 */
    FLAG_COUNT = 5000
};

/* What the player has done with another player at least once. Quests ask for the first three */
enum {
    FLAG_LINKED_NEARBY = 71,            /* DS Wireless Communications */
    FLAG_LINKED_OTHER_VERSION = 72,     /* the partner had Dusk */
    FLAG_LINKED_WIFI = 73,
    FLAG_LINKED_TRADE = 74,
    FLAG_LINKED_TRAINING = 75,          /* sent to training or brought back */
    FLAG_LINKED_BATTLE = 76,
    FLAG_LINKED_MATCHING = 77,
    FLAG_LINKED_WIFI_BATTLE = 78,
    FLAG_LINKED_WIFI_MATCHING = 79
};

/* The map, the player and the screens. 0xc1c to 0xc7f are cleared with every new map (Flag_ClearTemporary) */
enum {
    FLAG_AREAS_OFF = 0xbb9,             /* script command areas_off_sub: the areas of the sub screen do not work */
    FLAG_FARM_EVENT_STOP = 0xbbb,       /* the event on the farm view shall end */
    FLAG_FARM_EVENT_RUNS = 0xbbd,
    FLAG_NO_GATE_DISK = 0xbce,          /* the inventory refuses the disk that opens a gate from a dungeon to the CITY. ScriptCmd_MapLoadSub
                                         * sets it on the maps below 0x35 */
    FLAG_MAP_RESTORED = 0xc1d,          /* the map comes out of the save data: commands that would set it up do nothing */
    FLAG_NO_ENCOUNTERS = 0xc1e,         /* the steps of the player bring no battle */
    FLAG_LOADING_DONE = 0xc1f,          /* set by map_restart and load_game; map_000 shows a picture until it is on */
    FLAG_NO_MENU = 0xc21,               /* the main menu does not open */
    FLAG_BOX_UNUSED = 0xc26,            /* cleared with every message box, nobody sets or reads it */
    FLAG_EVENT_NEEDS_BOX = 0xc27,       /* the Digimon of the farm must not open the message box */
    FLAG_BOX_OF_EVENT = 0xc28,
    FLAG_BOX_AT_ONCE = 0xc29,           /* opened by box_open_now_sub */
    FLAG_BOX_OF_DIGIMON = 0xc2a,        /* a Digimon of the farm has the box */
    FLAG_PLAYER_STOPPED = 0xc2c,        /* the keys do not move the player */
    FLAG_FOLLOWERS_STOPPED = 0xc2d,
    FLAG_TITLE_MENU_CLOSED = 0xc34,     /* cleared when the title menu starts, set when it is over; only the scripts can ask for it */
    FLAG_SCENE_STAYS_DARK = 0xc39,      /* set by the scripts of map_281 and shared_10 before a scene: the screens are not faded in after it */
    FLAG_SAVE_EXISTS = 0xc3b,
    FLAG_STAY_DARK = 0xc41,             /* set with BATTLE_FLAG_NO_FADE_IN: the scripts leave out their fade-out, the screen is dark */
    FLAG_AFTER_BATTLE = 0xc4a,          /* set by the command battle; the farm view asks for it and clears it */
    FLAG_NEW_ITEM = 0xc4c               /* item_show has something to show */
};

/* The menus */
enum {
    FLAG_MENU_HAS_FARM = 0x53,          /* the main menu shows the button of the DigiFarm */
    FLAG_CLOSE_MAIN_MENU = 0xbc1,       /* an item was used that ends the whole menu */
    FLAG_EGG_SIZE_DONE = 0xc2e,         /* set by the scripts of EggSize_Task: all is over */
    FLAG_EGG_SIZE_SHOW_NAME = 0xc2f,
    FLAG_SKIP_DIGIVOLVE_CHECKS = 0xe6b  /* DigivolutionScreen_OnMenuCursor digivolves and degenerates without any condition, and both tests
                                         * of Digiconvert (Scan Data, free place) are left out too. Neither the C code nor a script sets it */
};

/* The farms */
enum {
    FLAG_FARM_EVENT_DUE = 0xbb8,        /* SaveData.trainingProgress has come to another event */
    FLAG_FARM_ROUND_DONE = 0xbbc,       /* it has come to its end, no more events until FarmTraining_ClearRound */
    FLAG_FOOD_ALARM_GIVEN = 0xbc2,      /* plus the number of the farm: FARM_EVENT_FOOD_ALARM comes once for each round;
                                         * FarmTraining_ClearRound forgets the fourth farm, so there it comes only once */
    FLAG_FARM_UNUSED_A = 0xbc6,         /* two more for each farm; only cleared, neither C nor a script sets or reads them */
    FLAG_FARM_UNUSED_B = 0xbca,
    FLAG_FARM_VIEW_PAUSED = 0xc3d,      /* AreaSave_Start sets it, the script of map_233 clears it; as long as it is set, nothing happens on
                                         * the farm view */
    FLAG_FARM_RESULT_EXTREME = 0xc43,   /* the goods failed badly or had a great success; the scripts read it */
    FLAG_FARM_TRAINING_RUNS = 0xc4b,    /* Farm_GetFood counts what the goods have brought during the round too */
    FLAG_EGG_HATCHES = 0xc4e,           /* the player has said yes to a DigiEgg on the farm, which then hatches */
    FLAG_FARM_EVENT_PLAYS = 0xc4f       /* from FarmEvent_Init to FarmEvent_End; FLAG_EVENT_NEEDS_BOX is not cleared meanwhile */
};

/* The wireless connection that is on */
enum {
    FLAG_LINK_FAILED = 0xc47,           /* Link_SetFailed */
    FLAG_LINK_WITH_ANYBODY = 0xc48,
    FLAG_LINK_OVER_WIFI = 0xc49
};

/* The quests and the places to go to */
enum {
    FLAG_QUEST_TAKEN = 0xc50,           /* a quest was taken on the quest screen; only the scripts can ask for it */
    FLAG_CITY_PLAZA_OPEN = 0xca3,       /* this and the next three: the places of the city that PlaceMenu_Open offers; set for a new game */
    FLAG_CITY_SIDE_AREA_OPEN = 0xca4,   /* west area of SunshineCITY, east area of DarkmoonCITY */
    FLAG_CITY_SOUTH_AREA_OPEN = 0xca5,
    FLAG_CITY_NORTH_AREA_OPEN = 0xca6,
    FLAG_DESTINATION_OPEN = 0xcb2,      /* plus the place on the map of destinations: it can be chosen */
    FLAG_DESTINATION_STAYS = 0xcf1,     /* plus the place: Flag_Set and Flag_Clear do not change FLAG_DESTINATION_OPEN any more */
    FLAG_ALL_QUESTS_DONE = 0xd57
};

/* Answers of Save_GetError; Save_ClearError says which of them can be overcome */
enum {
    SAVE_ERROR_NONE = 0,
    SAVE_ERROR_NO_LOCK = 1,     /* the system has no lock number left */
    SAVE_ERROR_CARD = 2,        /* the card did not answer with this type */
    SAVE_ERROR_BUFFER = 3,      /* address or size of the buffer cannot be used */
    SAVE_ERROR_NOT_EEPROM = 4,
    SAVE_ERROR_NOT_FLASH = 5,
    SAVE_ERROR_NO_SAVE = 6,     /* no slot has the id of this game */
    SAVE_ERROR_DAMAGED = 7,     /* the digest is wrong */
    SAVE_ERROR_TOO_BIG = 8,     /* the slot is larger than the backup memory */
    SAVE_ERROR_READ = 9,
    SAVE_ERROR_ACCESS = 10,
    SAVE_ERROR_OTHER = 11
};

/* Type of the backup memory for Save_Init: low byte 1 EEPROM, 2 flash, high byte the size as power of 2 in bytes. The names give
 * the size in kilobits */
enum {
    BACKUP_EEPROM_4K = 0x901,
    BACKUP_EEPROM_64K = 0xd01,
    BACKUP_EEPROM_512K = 0x1001,    /* what the game asks for */
    BACKUP_FLASH_2M = 0x1202
};

/* Digimon_FindDigivolution, if there is no species to answer */
enum {
    DIGIVOLVE_NOT_YET = -1,     /* there are next forms, but none has its conditions met */
    DIGIVOLVE_NO_FORM = 0x3a4   /* the species has no next form */
};

/* Digimon_GetStateBits: these and the bits DIGIMON_... of DigimonData.flags */
enum {
    DIGIMON_STATE_NONE = 1,         /* there is no Digimon */
    DIGIMON_STATE_IN_PARTY = 0x20
};

/* Answers of Digimon_GetPlace */
enum {
    DIGIMON_ON_FARM = 0,
    DIGIMON_IN_PARTY = 1,
    DIGIMON_IN_BANK = 2,            /* in neither: in the DigiBank of the menus */
    DIGIMON_NOT_OWNED = 99
};

/* SaveDialog_Start: flags */
enum {
    SAVE_DIALOG_SUB = 1,                /* on the sub screen, else main screen */
    SAVE_DIALOG_ASK = 2,                /* first asks whether to save */
    SAVE_DIALOG_SILENT = 4,             /* no text but that of an error */
    SAVE_DIALOG_FOR_LINK = 8,           /* the question says that it is needed for the communication */
    SAVE_DIALOG_NO_CONFIRM = 0x10,      /* the message at the end goes away only after the given time */
    SAVE_DIALOG_START_ON_YES = 0x20     /* cursor of the question */
};

/* SaveDialog_GetResult */
enum {
    SAVE_DIALOG_RUNNING = -1,
    SAVE_DIALOG_REFUSED = 0,
    SAVE_DIALOG_SAVED = 1,
    SAVE_DIALOG_FAILED = 2
};

/* ---- types ---- */

/* What the load screen shows of a save */
typedef struct SaveInfo {
    s32 playTime;       /* in steps of PLAY_TIME_SECOND */
    u16 map;            /* 0xffff = none */
    u8 tamerRank;       /* TAMER_... */
} SaveInfo; /* 0x08 */

/* ---- variables ---- */

extern const u8 gMapPlaceNames[0x109];  /* by map: number of the name of the place */
extern const u16 gElementIcons[];
extern u16 gDropTableId;                /* the record of each kind that was read last, 0xffff = none */
extern u16 gEvolutionFileId;
extern u16 gEncounterFileId;
extern u16 gEquipFileId;
extern u16 gEnemyFileId;
extern u16 gSpeciesFileId;
extern SaveInfo gSaveInfo;

/* ---- functions, by the file that defines them ---- */

/* save/backup_memory.c */
void SaveData_SetId(void *save, const void *idText); /* idText: up to 7 letters */
s32 Save_Init(s32 type, void *save); /* BACKUP_... */
void Save_Update(void);
s32 Save_GetSectorSize(void);
s32 Save_SetBuffer(void *buffer, s32 slotSize);
s32 Save_GetError(void); /* SAVE_ERROR_... */
s32 Save_ClearError(void);
s32 Save_IsReady(void);
s32 Save_StartLoad(void *data, s32 size);
s32 Save_StartWrite(void *data, s32 size);
s32 Save_StartErase(void);
s32 Save_IsDone(void);
void Save_Reset(void);
s32 Save_HasNoSlot(void);
s32 Species_GetListSize(void);

/* save/save_data.c */
void SaveData_Start(void);
void Script_DoNothing(void *thread);
void Digimon_DegenerateAll(void *thread);
void Digimon_RaiseToLevel(struct DigimonData *digimon, s32 level);
void SaveData_Init(struct SaveData *save);
u32 SaveData_NextId(void);
void Flag_Set(s32 flag);
void Flag_Clear(s32 flag);
s32 Flag_Test(s32 flag);
void Flag_ClearTemporary(void);
void Screen_SetMode(s32 mode);
void Digimon_ResetName(DigimonData *digimon);
u16 *Digimon_GetName(void *digimon);
s32 Digimon_CountOwned(void);
s32 Digimon_GetPlace(s32 id); /* DIGIMON_ON_FARM ... */
s32 Digimon_CountSpecies(s32 species);
s32 Digimon_CountPersonality(u8 personality);
s32 Digimon_CountFamily(u8 family);
s32 Digimon_CountStage(u8 stage);
s32 Species_GetCharacter(s32 species);
s32 Species_FindByCharacter(s32 character);
s32 Species_GetBattleSprite(s32 species);
u16 Species_GetFace(s32 species);
u16 Species_GetBattleIcon(s32 species);
s32 Species_GetStage(s32 species); /* STAGE_... */
u16 Player_GetCharacter(u16 character);
s32 Stage_GetRank(s32 stage);
s32 Species_GetFamily(s32 species); /* FAMILY_..., -1 for a wrong number */
void Party_SetId(s32 place, s32 id);
s32 Party_Remove(s32 id);
s32 Party_RemoveOnly(s32 id);
s32 Party_GetId(s32 place);
s32 Party_Find(s32 id);
void Digimon_AddFlagsById(s32 id, u16 flags); /* DIGIMON_GUEST ... */
void Digimon_AddFlags(void *digimon, u16 flags);
void Digimon_ClearFlagsById(s32 id, u16 flags);
void Digimon_ClearFlags(void *digimon, u16 flags); /* digimon 0: all of the player */
u16 Digimon_GetFlagsById(s32 id);
u16 Digimon_GetFlags(void *digimon); /* 0 when digimon is 0 */
s32 Party_Count(void);
s32 Digimon_Create(s32 species); /* the number of the record, for Digimon_GetByIndex, or -1 */
void Digimon_Delete(s32 id);
void Digimon_Init(s32 species, void *digimon);
void EvoLine_Init(EvoLine *line, s32 species);
s32 Digimon_Digivolve(struct DigimonData *digimon, s32 species, void *newTrait); /* newTrait: one halfword */
s32 Digimon_Degenerate(struct DigimonData *digimon, s32 species, void *newTrait);
void Digimon_InitFromScanData(struct DigimonData *digimon, s32 species);
s32 Digimon_MeetsDigivolveCondition(struct DigimonData *digimon, s32 species, s32 number); /* number: which of the three conditions */
s32 Digimon_FindDigivolution(struct DigimonData *digimon); /* a species or DIGIVOLVE_... */
s32 Digimon_MeetsDegenerateCondition(struct DigimonData *digimon, s32 species, s32 number);
s32 Digimon_FindIndex(s32 id);
void *Digimon_Find(s32 id); /* DigimonData or 0 */
void *Digimon_GetByIndex(s32 index); /* DigimonData or 0; its id is 0 if the place is free */
s32 Digimon_FindFree(void);
/* The records of the tables and files; 0 for a wrong number. Those of species, evolutions and enemies are good until one of another
 * file is read */
void *Species_GetRecord(s32 species); /* Species */
void *Enemy_GetRecord(s32 enemy);
void *Equip_GetRecord(u32 item);
void *Item_GetRecord(u16 item); /* ItemRow */
void *Evolution_GetRecord(s32 species); /* EvoData of save_data.c */
void *Move_GetRecord(u16 move); /* MoveRow */
void *Trait_GetRecord(u16 trait); /* TraitRow */
void *Species_GetList(void);
s32 Species_GetListCount(void);
void *Party_GetIds(void);
u32 Party_GetActive(s32 number); /* id of the first, second or third Digimon among the first five places */
u32 Party_GetReserve(s32 number); /* the same for the places five to seven */
void Party_SetAll(const s32 *ids); /* ten ids */
s32 Party_Add(s32 id);
void Party_Swap(s32 placeA, s32 placeB);
s16 Species_CountOwned(void);
void Species_SetOwned(s32 species);
s32 Species_WasOwned(s32 species);
s16 Species_CountRegistered(void);
void Species_Register(s32 species);
s32 Species_IsRegistered(s32 species);
void Species_SetGotFromFriend(s32 species);
s32 Species_WasGotFromFriend(s32 species);
u8 TamerRank_Get(void); /* TAMER_... */
void TamerRank_Raise(void);
/* Icons; spriteId 0xffff = make a new sprite. They return the number of the sprite */
s32 Element_CreateIconMain(u32 element, s16 x, s16 y, u16 palette, u16 spriteId);
s32 Element_CreateIconSub(u32 element, s16 x, s16 y, u16 palette, u16 spriteId);
s32 Family_CreateIconMain(u16 family, s32 x, s32 y, u16 palette, u16 spriteId);
s32 Family_CreateIconSub(u16 family, s32 x, s32 y, s32 palette, u16 spriteId);
void Family_SetIconMain(u32 family, u16 spriteId);
void Family_SetIconSub(u32 family, u16 spriteId);
s32 Stage_CreateIconMain(s32 species, s32 x, s32 y, u16 palette, u16 spriteId);
s32 Stage_CreateIconSub(s32 species, s32 x, s32 y, u16 palette, u16 spriteId);
void Stage_SetIconMain(s32 species, u16 spriteId);
void Stage_SetIconSub(s32 species, u16 spriteId);
s32 Equip_CreateFamilyIconMain(u32 family, s16 x, s16 y, u16 palette, u16 spriteId);
s32 Equip_CreateFamilyIconSub(u32 family, s16 x, s16 y, u16 palette, u16 spriteId);
void Equip_SetFamilyIconMain(u32 family, u16 spriteId);
void Equip_SetFamilyIconSub(u32 family, u16 spriteId);
s16 Digimon_AddFriendship(s32 id, s32 add);
s32 Digimon_LowerFriendship(s32 id, s32 less);
s32 TamerPoints_Add(s32 add);
s32 TamerPoints_Get(void);
u32 Money_Add(s32 add);
s32 Money_Get(void);
s32 TrainingRound_Add(s16 add);
void Player_SetHero(s32 second);
s32 SpeciesCount_AddMet(s32 species, s32 add);
s32 SpeciesCount_AddDefeated(s32 species, s32 add);
s32 SpeciesCount_SumDefeated(void);
s32 ScanData_Add(s32 species, s32 add); /* percent */
u32 ScanData_Get(s32 species); /* percent */
void *SpeciesCount_Get(s32 species);
s32 Record_UpdateDamage(long damage);
void Party_HealAll(void);
void Record_UpdateLevel(void);
s32 Record_GetLevel(void);
void QuestClient_Set(s32 id);
void QuestClient_Clear(void);
s32 QuestClient_Get(void);
void PlayTime_StartTask(void);
s32 PlayTime_Get(s32 *hours, s32 *minutes, s32 *seconds); /* seconds may be 0 */
void PlayTime_Split(u32 time, u32 *hours, u32 *minutes, u32 *seconds);
void PlayTime_StartCounting(void);
u16 Digimon_GetStateBits(struct DigimonData *digimon); /* DIGIMON_STATE_... */
s32 Digimon_CountInWirelessTraining(void);
u16 WirelessRecord_AddWins(s16 add);
u16 WirelessRecord_AddLosses(s16 add);
void Lineage_SetParents(void *digimon, const void *parentA, u16 *nameA, const void *parentB, u16 *nameB); /* the names are those of the parents' owners */
Lineage *Digimon_GetLineage(DigimonData *digimon);
void Name_FromBytes(u16 *dst, const u8 *src); /* bytes to halfwords, up to 0xff */
void Lineage_ReplaceNames(Lineage *lineage);
u16 *Place_GetNameOfMap(s32 map);

/* save/save_request.c */
void SaveRequest_Init(void);
void SaveRequest_Save(void);
void SaveRequest_Load(void);
s32 SaveRequest_IsDone(void);
s32 SaveRequest_Update(void);

/* save/save_screen.c */
void SaveScreen_Open(void);
u8 SaveScreen_IsClosed(void);
void LoadGame_Start(void *thread); /* thread is not read */
u8 LoadGame_GetResult(void);

/* save/save_dialog.c */
void SaveDialog_Start(s32 flags, s32 spritePriority, s32 paletteSlot, s32 messageFrames);
s32 SaveDialog_GetResult(void);

#endif
