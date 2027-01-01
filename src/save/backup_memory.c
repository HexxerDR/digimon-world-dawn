/* arm9 0x020297D0-0x0202A56C, 28 functions: saving to the backup memory.
 *   .bss    0x02134984-0x02134A40   the save state with its hash context and digest
 * How it works: the backup memory is divided into slots as large as the save data. Every write goes into the slot behind the
 * newest one and carries a counter that is one higher, so the older save stays until the new one is complete. The first 0x20
 * bytes of the save data (SaveHead) belong to this file: digest, id text, counter. */
#include "types.h"
#include "shared/nitro_sdk.h"
#include "shared/runtime.h"
#include "shared/save.h"
#include "shared/save_data.h"

/* ---- constants ---- */

/* Words of the head of a slot, as the state machines index the buffer: the digest, the id, the counter */
enum {
    DIGEST_WORDS = 4,
    ID_WORDS = 2,
    HEAD_ID = 4,
    HEAD_COUNTER = 6,
    HEAD_SIZE = 32          /* bytes that the search reads of each slot */
};

enum {
    ID_LENGTH = 7,          /* letters of the id text, a 0 stands behind them */
    ID_BYTES = 8,
    OS_LOCK_ID_ERROR = -3   /* OS_GetLockID: no number is left */
};

/* CARD_GetCurrentBackupType: the low byte of BACKUP_... */
enum {
    DEVICE_EEPROM = 1,
    DEVICE_FLASH = 2
};

/* CARDi_RequestStreamCommand (names of the SDK): what it does, how often it tries, how it checks what was written */
enum {
    CARD_REQ_READ_BACKUP = 6,
    CARD_REQ_WRITE_BACKUP = 7,
    CARD_REQ_PROGRAM_BACKUP = 8,
    CARD_RETRY_COUNT_MAX = 10,
    CARD_REQUEST_MODE_RECV = 0,
    CARD_REQUEST_MODE_SEND_VERIFY = 2
};

/* CardSave.status */
enum {
    STATUS_ERROR = -1,
    STATUS_OFF = 0,
    STATUS_OPENED = 1,      /* the card is known, the buffer still missing */
    STATUS_READY = 2,
    STATUS_LOADING = 3,
    STATUS_WRITING = 4
};

/* CardSave.state */
enum {
    STATE_IDLE = 0,
    STATE_WAIT_CARD = 1,    /* then comes CardSave.next */
    STATE_FIND_SLOT = 2,
    STATE_CHECK_HEAD = 3,
    STATE_UNUSED = 4,       /* nobody sets it */
    STATE_READ_SLOT = 5,
    STATE_CHECK_SLOT = 6,
    STATE_WRITE = 7,
    STATE_WRITE_AGAIN = 8,  /* guess: treated like 7, nobody sets it */
    STATE_WRITE_DONE = 9,
    STATE_ERASE = 10
};

/* ---- types ---- */

/* The id of the game: 8 bytes at 0x10 of the save data, copied into the state and compared with the block read back */
typedef struct {
    u32 w[ID_WORDS];
} SaveId;

/* The head of the save data that Save_Init gets */
typedef struct {
    u8 digest[0x10];
    SaveId id;          /* 0x10 */
} SaveHead;

typedef struct {
    u32 w[DIGEST_WORDS];
} SaveDigest;

/* Reads or writes `size` bytes at `offset` of the backup memory */
typedef s32 (*SaveAccess)(u32 offset, void *buffer, u32 size);

/* Saving */
typedef struct {
    s32 status;         /* 0x00: STATUS_... */
    s32 error;          /* 0x04: SAVE_ERROR_... */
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
    s32 current;        /* 0x38: counter of the newest slot, which is this number modulo slots; -1 = none */
    u32 index;          /* 0x3c: next slot to look at */
    s32 found;          /* 0x40 */
    s32 count;          /* 0x44: counter of the found slot */
    u32 offset;         /* 0x48 */
    s32 state;          /* 0x4c: STATE_... */
    s32 next;           /* 0x50: state after the card is ready */
    u8 hash[0x58];      /* 0x54: context of the hash functions */
    SaveDigest digest;  /* 0xac: digest of the block read back */
} CardSave;

/* ---- variables ---- */

/* 0x02134984 */
static CardSave sCardSave = { 0 };

/* ---- the functions of this file ---- */

s32 Save_AllocLock(void);
void Save_FreeLock(void);
u16 Save_GetLockId(void);
s32 Save_IsCardDone(void);
void Save_SetCardError(void);
void Save_UpdateLoad(void);
void Save_UpdateWrite(void);
void Save_StartSlotSearch(void);
s32 Save_ReadNextSlot(void);
s32 Save_ReadEeprom(u32 offset, void *buffer, u32 size);
s32 Save_WriteEeprom(u32 offset, void *buffer, u32 size);
s32 Save_ReadFlash(u32 offset, void *buffer, u32 size);
s32 Save_WriteFlash(u32 offset, void *buffer, u32 size);

/* ---- functions ---- */

/* 0x020297D0 writes the id text, up to 7 letters, into the head of the save data. */
void SaveData_SetId(void *save, const void *idText)
{
    SaveHead *head = save;
    u32 length = strlen(idText);

    MI_CpuFill8(&head->id, 0, ID_BYTES);
    if (length > ID_LENGTH) {
        strncpy((char *)&head->id, idText, ID_LENGTH);
    } else {
        strcpy((char *)&head->id, idText);
    }
}

/* 0x0202981C opens the backup memory: takes the id of the save data, gets a lock, asks the card for the type and chooses the
 * functions that read and write it. 0 = failed. */
s32 Save_Init(s32 type, void *save)
{
    SaveHead *head = save;
    s32 found;
    CardSave *g = &sCardSave;

    g->id = head->id;
    if (CARD_IsAvailable() == 0) {
        CARD_Init();
    }
    if (Save_AllocLock() == 0) {
        sCardSave.status = STATUS_ERROR;
        sCardSave.error = SAVE_ERROR_NO_LOCK;
        return 0;
    }
    CARD_LockBackup((u16)sCardSave.lockId);
    sCardSave.type = type;
    found = CARD_IdentifyBackup(type);
    if (found == 0) {
        sCardSave.status = STATUS_ERROR;
        sCardSave.error = SAVE_ERROR_CARD;
        sCardSave.result = CARD_GetResultCode();
    } else {
        sCardSave.status = STATUS_OPENED;
        sCardSave.error = SAVE_ERROR_NONE;
        switch (sCardSave.type) {
        case BACKUP_EEPROM_4K:
        case BACKUP_EEPROM_64K:
        case BACKUP_EEPROM_512K:
            sCardSave.read = Save_ReadEeprom;
            sCardSave.write = Save_WriteEeprom;
            break;
        case BACKUP_FLASH_2M:
            sCardSave.read = Save_ReadFlash;
            sCardSave.write = Save_WriteFlash;
            break;
        case 0:
        default:
            sCardSave.read = 0;
            sCardSave.write = 0;
            break;
        }
    }
    CARD_UnlockBackup((u16)sCardSave.lockId);
    return found;
}

/* 0x02029994 does the next step of a load or write; nothing while the status is ready or below. */
void Save_Update(void)
{
    if (sCardSave.status <= STATUS_READY) {
        return;
    }
    switch (sCardSave.status) {
    case STATUS_LOADING:
        Save_UpdateLoad();
        break;
    case STATUS_WRITING:
        Save_UpdateWrite();
        break;
    default:
        sCardSave.status = STATUS_ERROR;
        sCardSave.error = SAVE_ERROR_OTHER;
        break;
    }
}

/* 0x020299E4 size of the pieces the backup memory is written in; 0 before Save_Init and after Save_SetBuffer. */
s32 Save_GetSectorSize(void)
{
    if (sCardSave.status != STATUS_OPENED) {
        return 0;
    }
    return CARD_GetBackupPageSize();
}

/* 0x02029A08 gives the work buffer and the size of a slot. The address must be divisible by 4 and the size by the sector size;
 * works out how many slots there are and makes the library ready. 0 = failed. */
s32 Save_SetBuffer(void *buffer, s32 slotSize)
{
    s32 sectorSize;
    u32 totalSize;
    u32 slotSectors;
    u32 totalSectors;

    if (sCardSave.status != STATUS_OPENED) {
        return 0;
    }
    totalSize = CARD_GetBackupTotalSize();
    sectorSize = CARD_GetBackupPageSize();
    if (((u32)buffer & 3) != 0) {
        sCardSave.status = STATUS_ERROR;
        sCardSave.error = SAVE_ERROR_BUFFER;
        return 0;
    }
    if ((slotSize & (sectorSize - 1)) != 0) {
        sCardSave.status = STATUS_ERROR;
        sCardSave.error = SAVE_ERROR_BUFFER;
        return 0;
    }
    sCardSave.buffer = buffer;
    sCardSave.slotSize = slotSize;
    slotSectors = (u32)slotSize / (u32)sectorSize;
    totalSectors = totalSize / (u32)sectorSize;
    if (slotSectors > totalSectors) {
        sCardSave.status = STATUS_ERROR;
        sCardSave.error = SAVE_ERROR_TOO_BIG;
        return 0;
    }
    sCardSave.slots = totalSectors / slotSectors;
    sCardSave.status = STATUS_READY;
    sCardSave.error = SAVE_ERROR_NONE;
    return 1;
}

/* 0x02029AFC the last error, SAVE_ERROR_... */
s32 Save_GetError(void)
{
    return sCardSave.error;
}

/* 0x02029B0C forgets an error that can be overcome: after 1 to 5 the library is off, after a missing or damaged save it is ready
 * again, the others stay. Answers the status. */
s32 Save_ClearError(void)
{
    switch (sCardSave.error) {
    case SAVE_ERROR_NONE:
    case SAVE_ERROR_TOO_BIG:
    case SAVE_ERROR_READ:
    case SAVE_ERROR_ACCESS:
    case SAVE_ERROR_OTHER:
        break;
    case SAVE_ERROR_NO_LOCK:
    case SAVE_ERROR_CARD:
    case SAVE_ERROR_BUFFER:
    case SAVE_ERROR_NOT_EEPROM:
    case SAVE_ERROR_NOT_FLASH:
        sCardSave.status = STATUS_OFF;
        sCardSave.error = SAVE_ERROR_NONE;
        break;
    case SAVE_ERROR_NO_SAVE:
    case SAVE_ERROR_DAMAGED:
        sCardSave.status = STATUS_READY;
        sCardSave.error = SAVE_ERROR_NONE;
        break;
    }
    return sCardSave.status;
}

/* 0x02029B80 */
s32 Save_IsReady(void)
{
    return sCardSave.status == STATUS_READY;
}

/* 0x02029B9C starts to load the newest save into data; Save_Update does the work. 0 = not ready. */
s32 Save_StartLoad(void *data, s32 size)
{
    if (sCardSave.status != STATUS_READY) {
        return 0;
    }
    sCardSave.status = STATUS_LOADING;
    sCardSave.data = data;
    sCardSave.size = size;
    sCardSave.state = STATE_FIND_SLOT;
    sCardSave.next = STATE_IDLE;
    MIi_CpuClear32(0, sCardSave.buffer, sCardSave.slotSize);
    return 1;
}

/* 0x02029BEC copies the data into the buffer and starts to write it; Save_Update does the work. 0 = not ready. */
s32 Save_StartWrite(void *data, s32 size)
{
    if (sCardSave.status != STATUS_READY) {
        return 0;
    }
    sCardSave.status = STATUS_WRITING;
    sCardSave.data = data;
    sCardSave.size = size;
    sCardSave.state = STATE_WRITE;
    sCardSave.next = STATE_IDLE;
    MIi_CpuClear32(0, sCardSave.buffer, sCardSave.slotSize);
    MIi_CpuCopy32(sCardSave.data, sCardSave.buffer, size);
    return 1;
}

/* 0x02029C54 starts to fill the newest slot with ones; the one before it counts as the newest then. 0 = not ready. */
s32 Save_StartErase(void)
{
    if (sCardSave.status != STATUS_READY) {
        return 0;
    }
    sCardSave.status = STATUS_WRITING;
    sCardSave.state = STATE_ERASE;
    sCardSave.next = STATE_IDLE;
    MIi_CpuClear32(-1, sCardSave.buffer, sCardSave.slotSize);
    return 1;
}

/* 0x02029CA0 true if nothing runs any more, with or without an error. */
s32 Save_IsDone(void)
{
    s32 status = sCardSave.status;

    if (status == STATUS_READY) {
        return 1;
    }
    if (status == STATUS_ERROR) {
        return 1;
    }
    return 0;
}

/* 0x02029CCC switches the library off: everything back to the first values. */
void Save_Reset(void)
{
    sCardSave.status = STATUS_OFF;
    sCardSave.error = SAVE_ERROR_NONE;
    sCardSave.result = 0;
    sCardSave.type = 0;
    sCardSave.lockId = 0;
    sCardSave.read = 0;
    sCardSave.write = 0;
    sCardSave.buffer = 0;
    sCardSave.slotSize = 0;
    sCardSave.data = 0;
    sCardSave.size = 0;
    sCardSave.current = -1;
    sCardSave.state = STATE_IDLE;
    sCardSave.next = STATE_IDLE;
}

/* 0x02029D18 gets a lock number from the system. 0 = none is left. */
s32 Save_AllocLock(void)
{
    s32 lockId;

    Save_FreeLock();
    lockId = OS_GetLockID();
    if (lockId == OS_LOCK_ID_ERROR) {
        sCardSave.lockId = 0;
        return 0;
    }
    sCardSave.lockId = lockId;
    return 1;
}

/* 0x02029D50 gives the lock number back. */
void Save_FreeLock(void)
{
    if (sCardSave.lockId != OS_LOCK_ID_ERROR && sCardSave.lockId != 0) {
        OS_ReleaseLockID(sCardSave.lockId);
    }
    sCardSave.lockId = 0;
}

/* 0x02029D8C */
u16 Save_GetLockId(void)
{
    return sCardSave.lockId;
}

/* 0x02029DA4 true if the last access to the card is over; keeps its result and unlocks the backup memory then. */
s32 Save_IsCardDone(void)
{
    s32 done = CARD_TryWaitBackupAsync();

    if (done != 0) {
        sCardSave.result = CARD_GetResultCode();
        CARD_UnlockBackup(sCardSave.lockId);
    }
    return done;
}

/* 0x02029DDC the card library failed: status and error for it. */
void Save_SetCardError(void)
{
    sCardSave.status = STATUS_ERROR;
    switch (sCardSave.error) {
    case SAVE_ERROR_NOT_EEPROM:
        sCardSave.error = SAVE_ERROR_ACCESS;
        break;
    case SAVE_ERROR_NONE:
    case SAVE_ERROR_NO_LOCK:
    case SAVE_ERROR_CARD:
    case SAVE_ERROR_BUFFER:
    case SAVE_ERROR_NOT_FLASH:
    default:
        sCardSave.error = SAVE_ERROR_OTHER;
        break;
    }
}

/* 0x02029E30 one step of loading: reads the heads of all slots and keeps the one with the highest counter and the right id, reads
 * this slot, compares its digest and copies it into the data. */
void Save_UpdateLoad(void)
{
    switch (sCardSave.state) {
    case STATE_FIND_SLOT:
        if (sCardSave.current != -1) {
            sCardSave.state = STATE_READ_SLOT;
            break;
        }
        Save_StartSlotSearch();
        break;
    case STATE_CHECK_HEAD:
        if (sCardSave.result == 0) {
            s32 i;
            s32 isSame;
            u32 *head = sCardSave.buffer;

            isSame = 1;
            for (i = 0; i < ID_WORDS; i++) {
                if (head[HEAD_ID + i] != sCardSave.id.w[i]) {
                    isSame = 0;
                    break;
                }
            }
            if (isSame && sCardSave.count < (s32)head[HEAD_COUNTER]) {
                sCardSave.found = sCardSave.index - 1;
                sCardSave.count = head[HEAD_COUNTER];
            }
            switch (Save_ReadNextSlot()) {
            case -1:
                sCardSave.status = STATUS_ERROR;
                sCardSave.error = SAVE_ERROR_READ;
                break;
            case 0:
                if (sCardSave.found > -1) {
                    sCardSave.state = STATE_FIND_SLOT;
                    sCardSave.current = sCardSave.count;
                } else {
                    sCardSave.status = STATUS_ERROR;
                    sCardSave.error = SAVE_ERROR_NO_SAVE;
                }
                break;
            case 1:
                break;
            }
        } else {
            Save_SetCardError();
        }
        break;
    case STATE_READ_SLOT: {
        u32 slot = sCardSave.current % sCardSave.slots;

        sCardSave.error = sCardSave.read(slot * sCardSave.slotSize, sCardSave.buffer, sCardSave.slotSize);
        if (sCardSave.error != 0) {
            sCardSave.status = STATUS_ERROR;
            sCardSave.state = STATE_IDLE;
        } else {
            sCardSave.state = STATE_WAIT_CARD;
            sCardSave.next = STATE_CHECK_SLOT;
        }
        break;
    }
    case STATE_CHECK_SLOT:
        if (sCardSave.result == 0) {
            u32 *words = sCardSave.buffer;
            s32 differs;
            s32 i;

            sCardSave.digest = *(SaveDigest *)words;
            differs = 0;
            for (i = 0; i < DIGEST_WORDS; i++) {
                words[i] = 0;
            }
            DGT_Hash1Reset(sCardSave.hash);
            DGT_Hash1SetSource(sCardSave.hash, sCardSave.buffer, sCardSave.size);
            DGT_Hash1GetDigest_R(words, sCardSave.hash);
            for (i = 0; i < DIGEST_WORDS; i++) {
                if (words[i] != sCardSave.digest.w[i]) {
                    differs = 1;
                    break;
                }
            }
            if (differs) {
                sCardSave.status = STATUS_ERROR;
                sCardSave.error = SAVE_ERROR_DAMAGED;
            } else {
                MIi_CpuCopy32(sCardSave.buffer, sCardSave.data, sCardSave.size);
                sCardSave.status = STATUS_READY;
                sCardSave.error = SAVE_ERROR_NONE;
            }
        } else {
            Save_SetCardError();
        }
        sCardSave.state = STATE_IDLE;
        sCardSave.next = STATE_IDLE;
        sCardSave.data = 0;
        sCardSave.size = 0;
        break;
    case STATE_WAIT_CARD:
        if (Save_IsCardDone() != 0) {
            sCardSave.state = sCardSave.next;
        }
        break;
    default:
        break;
    }
}

/* 0x0202A0E8 one step of writing or erasing: raises the counter, works out the digest with its own place set to 0, writes the
 * buffer into the next slot and waits for the card. */
void Save_UpdateWrite(void)
{
    u32 *head;
    u32 slot;
    u32 offset;
    s32 i;

    switch (sCardSave.state) {
    case STATE_ERASE:
        slot = sCardSave.current % sCardSave.slots;
        offset = slot * sCardSave.slotSize;
        sCardSave.error = sCardSave.write(offset, sCardSave.buffer, sCardSave.slotSize);
        if (sCardSave.error != 0) {
            sCardSave.status = STATUS_ERROR;
            sCardSave.state = STATE_IDLE;
        } else {
            sCardSave.state = STATE_WAIT_CARD;
            sCardSave.next = STATE_WRITE_DONE;
        }
        if (sCardSave.current > -1) {
            sCardSave.current--;
        }
        return;
    case STATE_WRITE:
    case STATE_WRITE_AGAIN:
        head = sCardSave.buffer;
        if (sCardSave.current == -1) {
            sCardSave.current = head[HEAD_COUNTER];
        } else {
            sCardSave.current++;
            head[HEAD_COUNTER] = sCardSave.current;
        }
        slot = sCardSave.current % sCardSave.slots;
        offset = slot * sCardSave.slotSize;
        for (i = 0; i < DIGEST_WORDS; i++) {
            head[i] = 0;
        }
        DGT_Hash1Reset(sCardSave.hash);
        DGT_Hash1SetSource(sCardSave.hash, sCardSave.buffer, sCardSave.size);
        DGT_Hash1GetDigest_R(head, sCardSave.hash);
        sCardSave.error = sCardSave.write(offset, sCardSave.buffer, sCardSave.slotSize);
        if (sCardSave.error != 0) {
            sCardSave.status = STATUS_ERROR;
            sCardSave.state = STATE_IDLE;
            return;
        }
        sCardSave.state = STATE_WAIT_CARD;
        sCardSave.next = STATE_WRITE_DONE;
        return;
    case STATE_WRITE_DONE:
        if (sCardSave.result == 0) {
            sCardSave.status = STATUS_READY;
            sCardSave.error = SAVE_ERROR_NONE;
        } else {
            Save_SetCardError();
        }
        sCardSave.state = STATE_IDLE;
        sCardSave.next = STATE_IDLE;
        sCardSave.data = 0;
        sCardSave.size = 0;
        return;
    case STATE_WAIT_CARD:
        if (Save_IsCardDone() != 0) {
            sCardSave.state = sCardSave.next;
        }
        return;
    case STATE_IDLE:
    case STATE_FIND_SLOT:
    case STATE_CHECK_HEAD:
    case STATE_UNUSED:
    case STATE_READ_SLOT:
    case STATE_CHECK_SLOT:
        return;
    }
}

/* 0x0202A2D4 starts the search for the newest slot with the first one. */
void Save_StartSlotSearch(void)
{
    sCardSave.index = 0;
    sCardSave.found = -1;
    sCardSave.count = -1;
    Save_ReadNextSlot();
}

/* 0x0202A2FC starts to read the head of the next slot. 1 = started, 0 = there are no more slots, -1 = failed. */
s32 Save_ReadNextSlot(void)
{
    if (sCardSave.index < sCardSave.slots) {
        sCardSave.offset = sCardSave.index * sCardSave.slotSize;
        sCardSave.index++;
        sCardSave.error = sCardSave.read(sCardSave.offset, sCardSave.buffer, HEAD_SIZE);
        if (sCardSave.error != 0) {
            sCardSave.status = STATUS_ERROR;
            return -1;
        }
        sCardSave.state = STATE_WAIT_CARD;
        sCardSave.next = STATE_CHECK_HEAD;
        return 1;
    }
    return 0;
}

/* 0x0202A370 true if no slot with a save is known. */
s32 Save_HasNoSlot(void)
{
    return sCardSave.current == -1;
}

/* The four functions below start an access and answer 0, or an error if the card has another kind of backup memory. */

/* 0x0202A390 */
s32 Save_ReadEeprom(u32 offset, void *buffer, u32 size)
{
    u8 device = CARD_GetCurrentBackupType();

    if (device != DEVICE_EEPROM) {
        return SAVE_ERROR_NOT_EEPROM;
    }
    CARD_LockBackup(Save_GetLockId());
    CARDi_RequestStreamCommand(offset, (u32)buffer, size, 0, 0, 1, CARD_REQ_READ_BACKUP, 1, CARD_REQUEST_MODE_RECV);
    return SAVE_ERROR_NONE;
}

/* 0x0202A400 */
s32 Save_WriteEeprom(u32 offset, void *buffer, u32 size)
{
    u8 device = CARD_GetCurrentBackupType();

    if (device != DEVICE_EEPROM) {
        return SAVE_ERROR_NOT_EEPROM;
    }
    CARD_LockBackup(Save_GetLockId());
    CARDi_RequestStreamCommand((u32)buffer, offset, size, 0, 0, 1, CARD_REQ_PROGRAM_BACKUP, CARD_RETRY_COUNT_MAX,
        CARD_REQUEST_MODE_SEND_VERIFY);
    return SAVE_ERROR_NONE;
}

/* 0x0202A478 */
s32 Save_ReadFlash(u32 offset, void *buffer, u32 size)
{
    u8 device = CARD_GetCurrentBackupType();

    if (device != DEVICE_FLASH) {
        return SAVE_ERROR_NOT_FLASH;
    }
    CARD_LockBackup(Save_GetLockId());
    CARDi_RequestStreamCommand(offset, (u32)buffer, size, 0, 0, 1, CARD_REQ_READ_BACKUP, 1, CARD_REQUEST_MODE_RECV);
    return SAVE_ERROR_NONE;
}

/* 0x0202A4E8 */
s32 Save_WriteFlash(u32 offset, void *buffer, u32 size)
{
    u8 device = CARD_GetCurrentBackupType();

    if (device != DEVICE_FLASH) {
        return SAVE_ERROR_NOT_FLASH;
    }
    CARD_LockBackup(Save_GetLockId());
    CARDi_RequestStreamCommand((u32)buffer, offset, size, 0, 0, 1, CARD_REQ_WRITE_BACKUP, CARD_RETRY_COUNT_MAX,
        CARD_REQUEST_MODE_SEND_VERIFY);
    return SAVE_ERROR_NONE;
}

/* 0x0202A560 number of entries of gSpeciesList (Species_GetListCount hands it on). Nothing to do with saving: it stands in this
 * file because of its place in the ROM. */
s32 Species_GetListSize(void)
{
    return SPECIES_LIST_COUNT;
}
