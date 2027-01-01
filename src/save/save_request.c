/* arm9 0x0205A710-0x0205AD1C, 7 functions. Compiler flag: -ipa file.
 * Requests to the save library (backup_memory.c): a menu asks for loading or saving and waits for SaveRequest_IsDone;
 * SaveRequest_Update does the steps, with a repair by erasing when loading fails. Meanwhile the game ignores the lid and the
 * reset buttons.
 *   .data   0x0211FA10 "DSDIG2"
 *   .bss    0x02170E60 the save state, 0x10 bytes */
#include "types.h"
#include "shared/graphics.h"
#include "shared/heap.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_block.h"

/* ---- constants ---- */

/* SaveRequest.state */
enum {
    SAVE_REQUEST_IDLE = 0,          /* takes the next request */
    SAVE_REQUEST_RUNNING = 1,
    SAVE_REQUEST_FAILED = 9999
};

/* Answers of SaveRequest_Update and SaveRequest_Open */
enum {
    REQUEST_ERROR = -1,             /* no backup memory, or an error that is not one of the card or the data */
    REQUEST_GIVEN_UP = 0,           /* error of the card or the data, or the buffer was refused */
    REQUEST_GOES_ON = 1
};

enum {
    SAVE_SIZE = 0x7b2c              /* the used part of the save data */
};

/* ---- types ---- */

/* The waiting requests (1 = asked for) and how often each was started, 16 bytes */
typedef struct SaveRequest {
    u16 state;          /* 0x00 */
    u8 pad2[2];
    u8 load;            /* 0x04 */
    u8 save;            /* 0x05 */
    u8 repair;          /* 0x06: erase before loading is tried again; loading sets it when no good slot was found */
    u8 erase;           /* 0x07: before the first save on a new card */
    u8 loadTries;       /* 0x08 */
    u8 saveTries;       /* 0x09: only written */
    u8 repairTries;     /* 0x0A: only written */
    u8 eraseTries;      /* 0x0B */
    void *buffer;       /* 0x0C: work memory of the save library */
} SaveRequest;

/* ---- variables ---- */

/* 0x0211FA10 stands in every save */
char gSaveSignature[] = "DSDIG2";

/* 0x02170E60 */
SaveRequest gSaveRequest;

/* ---- the functions of this file ---- */

s32 SaveRequest_Open(void);
void SaveRequest_FreeBuffer(void);

/* ---- functions ---- */

/* 0x0205A710 at the start of the game */
void SaveRequest_Init(void)
{
    __clear(&gSaveRequest, sizeof(gSaveRequest));
    SaveData_SetId(&gSaveData, gSaveSignature);
    Save_Reset();
}

/* SaveRequest_Save, SaveRequest_IsDone, SaveRequest_FreeBuffer and SaveRequest_Update reach gSaveRequest by a local pointer and by
 * name: the ROM has its address twice in each of them, in two registers. */

/* 0x0205A74C asks for saving; a card without any save is erased first */
void SaveRequest_Save(void)
{
    SaveRequest *request = &gSaveRequest;

    gSaveRequest.save = 1;
    if (Save_HasNoSlot() != 0) {
        request->erase = 1;
    }
    Game_IgnoreLid();
    Game_ForbidReset();
}

/* 0x0205A784 asks for loading */
void SaveRequest_Load(void)
{
    gSaveRequest.load = 1;
    Game_IgnoreLid();
    Game_ForbidReset();
}

/* 0x0205A7A4 1 = nothing is waiting or running; then lid and reset work again */
s32 SaveRequest_IsDone(void)
{
    SaveRequest *request = &gSaveRequest;

    if (gSaveRequest.state == SAVE_REQUEST_IDLE && request->load == 0 && request->save == 0 && request->repair == 0
            && request->erase == 0) {
        Game_WatchLid();
        Game_AllowReset();
        return 1;
    }
    return 0;
}

/* 0x0205A7F8 opens the backup memory and gives the library its buffer. Answers REQUEST_... */
s32 SaveRequest_Open(void)
{
    SaveRequest *request = &gSaveRequest;       /* the ROM takes the address before the first call */
    s32 extra;
    s32 size;
    s32 sectorSize;

    if (Save_Init(BACKUP_EEPROM_512K, &gSaveData) == 0) {
        Game_WatchLid();
        Game_AllowReset();
        return REQUEST_ERROR;
    }
    /* SAVE_SIZE rounded up to whole sectors */
    sectorSize = Save_GetSectorSize();
    if ((SAVE_SIZE & (sectorSize - 1)) != 0) {
        extra = sectorSize;
    } else {
        extra = 0;
    }
    size = SAVE_SIZE & ~(sectorSize - 1);
    request->buffer = HeapAlloc(size + extra, 4);
    if (Save_SetBuffer(request->buffer, size + extra) != 0) {
        return REQUEST_GOES_ON;
    }
    Game_WatchLid();
    Game_AllowReset();
    return REQUEST_GIVEN_UP;
}

/* 0x0205A8D8 */
void SaveRequest_FreeBuffer(void)
{
    SaveRequest *request = &gSaveRequest;

    if (gSaveRequest.buffer != 0) {
        HeapFree(request->buffer);
        request->buffer = 0;
    }
}

/* 0x0205A928 one step; the caller repeats it every frame. Answers REQUEST_...; REQUEST_GOES_ON also when nothing is asked for. */
s32 SaveRequest_Update(void)
{
    SaveRequest *request = &gSaveRequest;
    s32 result;

    Save_Update();
    switch (gSaveRequest.state) {
    default:
    case SAVE_REQUEST_IDLE:
        if (request->repair != 0) {
            request->repairTries = 1;
            request->repair = 0;
            result = SaveRequest_Open();
            if (result != REQUEST_GOES_ON) {
                return result;
            }
            if (Save_IsReady() == 0 || Save_StartErase() == 0) {
                request->state = SAVE_REQUEST_FAILED;
                return REQUEST_GOES_ON;
            }
            request->state = SAVE_REQUEST_RUNNING;
        } else if (request->erase != 0) {
            request->eraseTries++;
            request->erase = 0;
            result = SaveRequest_Open();
            if (result != REQUEST_GOES_ON) {
                return result;
            }
            if (Save_IsReady() == 0 || Save_StartErase() == 0) {
                request->state = SAVE_REQUEST_FAILED;
                return REQUEST_GOES_ON;
            }
            request->state = SAVE_REQUEST_RUNNING;
        } else if (request->save != 0) {
            request->saveTries = 1;
            request->save = 0;
            result = SaveRequest_Open();
            if (result != REQUEST_GOES_ON) {
                return result;
            }
            memcpy(request->buffer, &gSaveData, SAVE_SIZE);
            if (Save_IsReady() == 0 || Save_StartWrite(&gSaveData, SAVE_SIZE) == 0) {
                request->state = SAVE_REQUEST_FAILED;
                return REQUEST_GOES_ON;
            }
            request->state = SAVE_REQUEST_RUNNING;
        } else if (request->load != 0) {
            request->loadTries++;
            request->load = 0;
            result = SaveRequest_Open();
            if (result != REQUEST_GOES_ON) {
                return result;
            }
            if (Save_IsReady() == 0 || Save_StartLoad(&gSaveData, SAVE_SIZE) == 0) {
                request->state = SAVE_REQUEST_FAILED;
                return REQUEST_GOES_ON;
            }
            request->state = SAVE_REQUEST_RUNNING;
        }
        break;
    case SAVE_REQUEST_RUNNING:
        if (Save_GetError() != SAVE_ERROR_NONE) {
            request->state = SAVE_REQUEST_FAILED;
            break;
        }
        if (Save_IsDone() != 0) {
            SaveRequest_FreeBuffer();
            if (request->eraseTries == 1) {
                /* a new card is erased twice */
                request->state = SAVE_REQUEST_IDLE;
                request->erase = 1;
            } else {
                request->state = SAVE_REQUEST_IDLE;
                if (request->load == 0) {
                    request->loadTries = 0;
                }
                if (request->save == 0) {
                    request->saveTries = 0;
                }
                if (request->repair == 0) {
                    request->repairTries = 0;
                }
                if (request->erase == 0) {
                    request->eraseTries = 0;
                }
            }
        }
        break;
    case SAVE_REQUEST_FAILED:
        switch (Save_GetError()) {
        case SAVE_ERROR_NO_LOCK:
        case SAVE_ERROR_CARD:
        case SAVE_ERROR_BUFFER:
        case SAVE_ERROR_NOT_EEPROM:
        case SAVE_ERROR_NOT_FLASH:
            Save_Reset();
            request->state = SAVE_REQUEST_IDLE;
            request->load = 0;
            request->save = 0;
            request->repair = 0;
            request->erase = 0;
            request->loadTries = 0;
            request->saveTries = 0;
            request->repairTries = 0;
            request->eraseTries = 0;
            SaveRequest_FreeBuffer();
            Save_ClearError();
            Game_WatchLid();
            Game_AllowReset();
            return REQUEST_GIVEN_UP;
        case SAVE_ERROR_DAMAGED:
            if (request->loadTries >= 2) {
                Save_Reset();
                request->state = SAVE_REQUEST_IDLE;
                request->load = 0;
                request->save = 0;
                request->repair = 0;
                request->erase = 0;
                request->loadTries = 0;
                request->saveTries = 0;
                request->repairTries = 0;
                request->eraseTries = 0;
                SaveRequest_FreeBuffer();
                Save_ClearError();
                Game_WatchLid();
                Game_AllowReset();
                return REQUEST_GIVEN_UP;
            }
            /* erase, then load once more: the slot before the damaged one */
            request->state = SAVE_REQUEST_IDLE;
            request->load = 1;
            request->save = 0;
            request->repair = 1;
            request->erase = 0;
            request->saveTries = 0;
            request->repairTries = 0;
            request->eraseTries = 0;
            SaveRequest_FreeBuffer();
            Save_ClearError();
            break;
        case SAVE_ERROR_NO_SAVE:
            request->state = SAVE_REQUEST_IDLE;
            request->load = 0;
            request->save = 0;
            request->repair = 0;
            request->erase = 0;
            request->loadTries = 0;
            request->saveTries = 0;
            request->repairTries = 0;
            request->eraseTries = 0;
            SaveRequest_FreeBuffer();
            Save_ClearError();
            Game_WatchLid();
            Game_AllowReset();
            return REQUEST_GIVEN_UP;
        case SAVE_ERROR_NONE:
        case SAVE_ERROR_TOO_BIG:
        case SAVE_ERROR_READ:
        case SAVE_ERROR_ACCESS:
        case SAVE_ERROR_OTHER:
        default:
            request->state = SAVE_REQUEST_IDLE;
            request->load = 0;
            request->save = 0;
            request->repair = 0;
            request->erase = 0;
            request->loadTries = 0;
            request->saveTries = 0;
            request->repairTries = 0;
            request->eraseTries = 0;
            SaveRequest_FreeBuffer();
            Save_ClearError();
            Game_WatchLid();
            Game_AllowReset();
            return REQUEST_ERROR;
        }
        break;
    }
    return REQUEST_GOES_ON;
}
