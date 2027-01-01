/* arm9 0x020DC448-0x020DD26C, 33 functions, with the file's own variable (.bss 0x021FA878-0x021FA87C).
 * Helpers of the wireless session: the transfer of large blocks in parts of 64 bytes, the friend list in the save data (over the
 * library DWC), the names of the players and the receive buffer of a session.
 * The border at 0x020DC448 comes from the data: the variable of 4 bytes stands behind the 64 bytes of 0x021FA838. */
#include "types.h"
#include "shared/dwc.h"
#include "shared/heap.h"
#include "shared/nitro_sdk.h"
#include "shared/wireless.h"

/* ---- constants ---- */

/* WirelessTransfer.error, Transfer_GetError */
enum {
    TRANSFER_OK = 0,
    TRANSFER_TOO_LARGE = 2,     /* the block does not fit into the buffer */
    TRANSFER_PART_MISSING = 3
};

enum {
    WIFI_GAME_CODE = 0x41335645 /* 'A3VE' */
};

/* ---- types ---- */

/* The running transfer: the block that goes out and the place for the block that comes in. 0x34 bytes */
typedef struct WirelessTransfer {
    u8 version;
    s32 tag;                /* 0x04: WIRELESS_NO_DATA = nothing to send */
    u32 size;               /* 0x08 */
    u32 partSize;           /* 0x0c */
    u32 offset;             /* 0x10 */
    u32 partCount;          /* 0x14 */
    u32 partIndex;          /* 0x18: parts sent */
    const u8 *src;          /* 0x1c: next part */
    u32 dstSize;            /* 0x20 */
    u32 lastIndex;          /* 0x24: last part received */
    u8 *dst;                /* 0x28 */
    void (*onDone)(u32 sender, s32 tag, u32 total);   /* 0x2c: called when a block is complete. sender: its version */
    u8 error;               /* 0x30: TRANSFER_ */
} WirelessTransfer;

/* ---- the functions of this file (the others stand in the shared headers) ---- */

s32 FriendRoster_HasUserData(const FriendRoster *roster);

/* ---- variables ---- */

/* 0x021FA878 0 = no session is open */
static WirelessTransfer *sTransfer;

/* ---- functions: the transfer ---- */

/* 0x020DC448 makes the transfer of a session. version: goes out with every packet */
void Transfer_Create(u8 version)
{
    WirelessTransfer *transfer = WirelessMemory_Alloc(sizeof(WirelessTransfer), 32);

    sTransfer = transfer;
    transfer->version = version;
    Transfer_ResetSend();
    Transfer_ResetReceive();
}

/* 0x020DC478 frees the transfer */
void Transfer_Delete(void)
{
    if (sTransfer != 0) {
        WirelessMemory_Free(sTransfer);
        sTransfer = 0;
    }
}

/* 0x020DC4A4 nothing to send any more; the next block can come */
void Transfer_ResetSend(void)
{
    WirelessTransfer *transfer = sTransfer;
    u32 ok = (transfer != 0);

    if (!ok) {
        return;
    }
    transfer->tag = WIRELESS_NO_DATA;
    transfer->size = 0;
    transfer->partSize = 0;
    transfer->offset = 0;
    transfer->partCount = 0;
    transfer->partIndex = 0;
    transfer->src = 0;
}

/* 0x020DC4EC no buffer and no function for a block that comes in */
void Transfer_ResetReceive(void)
{
    WirelessTransfer *transfer = sTransfer;
    u32 ok = (transfer != 0);

    if (!ok) {
        return;
    }
    transfer->dstSize = 0;
    transfer->dst = 0;
    transfer->lastIndex = 0;
    transfer->onDone = 0;
    transfer->error = TRANSFER_OK;
}

/* 0x020DC528 registers a block; Transfer_MakePacket then gives it out part by part. Answers 0 while the last one is not done */
s32 Transfer_Send(const void *src, s32 size, s32 tag)
{
    WirelessTransfer *transfer = sTransfer;
    u32 ok = (transfer != 0);

    if (!ok) {
        return 0;
    }
    if (transfer->tag != WIRELESS_NO_DATA) {
        return 0;
    }
    transfer->tag = tag;
    transfer->size = size;
    transfer->partSize = WIRELESS_PART_SIZE;
    transfer->offset = 0;
    transfer->partCount = ((u32)size + (WIRELESS_PART_SIZE - 1)) / WIRELESS_PART_SIZE;
    transfer->partIndex = 0;
    if (transfer->partCount == 1) {
        transfer->partSize = size;
    }
    transfer->src = src;
    return 1;
}

/* 0x020DC5A4 buffer for the blocks that come in, and the function that is called when one is complete */
void Transfer_SetReceiver(void *dst, u32 size, void (*onDone)(u32 version, s32 tag, u32 total))
{
    WirelessTransfer *transfer = sTransfer;
    u32 ok = (transfer != 0);

    if (ok) {
        transfer->dstSize = size;
        transfer->dst = dst;
        transfer->onDone = onDone;
    }
}

/* 0x020DC5D0 fills a WirelessPacket: step and name of the own console and the next part of the block. name: FriendName or 0.
 * Answers 0 if there is no block to send; the packet says so (WIRELESS_NO_DATA) */
s32 Transfer_MakePacket(void *packet, s32 step, const void *name)
{
    WirelessPacket *out = packet;
    s32 hasData = 1;
    WirelessTransfer *transfer = sTransfer;
    s32 ready = 0;
    u32 ok = (transfer != 0);
    u32 next;                   /* number of the next part, then its size */

    if (!ok) {
        return 0;
    }
    out->step = step;
    if (name != 0) {
        FriendName_Copy(name, &out->name);
    }
    if (sTransfer->onDone != 0) {
        ready = 1;
    }
    if (transfer->tag == WIRELESS_NO_DATA) {
        out->version = sTransfer->version;
        out->tag = WIRELESS_NO_DATA;
        out->offset = 0;
        out->size = 0;
        MI_CpuFill8(out->data, 0, WIRELESS_PART_SIZE);
        out->ready = ready;
        hasData = 0;
    } else {
        transfer->partIndex++;
        out->version = sTransfer->version;
        out->tag = transfer->tag;
        out->offset = transfer->offset;
        out->size = transfer->partSize;
        out->total = transfer->size;
        MI_CpuCopy8(transfer->src, out->data, transfer->partSize);
        out->ready = ready;
        out->index = transfer->partIndex;
        transfer->src += transfer->partSize;
        transfer->offset += transfer->partSize;
        next = transfer->partIndex;
        next++;
        if (next < transfer->partCount) {
            transfer->partSize = WIRELESS_PART_SIZE;
        } else if (next == transfer->partCount) {
            next = transfer->size & (WIRELESS_PART_SIZE - 1);
            if (next == 0) {
                next = WIRELESS_PART_SIZE;
            }
            transfer->partSize = next;
        } else if (next > transfer->partCount) {
            Transfer_ResetSend();
        }
    }
    return hasData;
}

/* 0x020DC72C takes a WirelessPacket of the partner and puts its part into the buffer. With the last part it calls the function of
 * Transfer_SetReceiver and answers 1. The parts have to come in their order, see Transfer_GetError */
s32 Transfer_TakePacket(const void *packet)
{
    const WirelessPacket *in = packet;
    WirelessTransfer *transfer = sTransfer;
    s32 complete = 0;
    u32 ok = (transfer != 0);
    u32 dstSize;
    u8 *dst;
    void (*onDone)(u32 version, s32 tag, u32 total);

    if (!ok) {
        return 0;
    }
    if (in->tag == WIRELESS_NO_DATA) {
        return 0;
    }
    transfer->error = TRANSFER_OK;
    dstSize = transfer->dstSize;
    if (dstSize == 0 || (dst = transfer->dst) == 0) {
        return 0;
    }
    if (in->total > dstSize) {
        transfer->error = TRANSFER_TOO_LARGE;
        return 0;
    }
    if (transfer->lastIndex + 1 != in->index) {
        transfer->error = TRANSFER_PART_MISSING;
        return 0;
    }
    MI_CpuCopy8(in->data, dst + in->offset, in->size);
    transfer->lastIndex = in->index;
    if (in->total == in->size + in->offset) {
        onDone = transfer->onDone;
        if (onDone != 0) {
            onDone(in->version, in->tag, in->total);
        }
        transfer->lastIndex = 0;
        complete = 1;
    }
    return complete;
}

/* 0x020DC81C error of the last packet taken, 0 = none; the two kinds of session break off with any other */
s32 Transfer_GetError(void)
{
    WirelessTransfer *transfer = sTransfer;
    u32 ok = (transfer != 0);

    if (ok == 0) {
        return 0;
    }
    return transfer->error;
}

/* ---- functions: the friend list in the save data ---- */

/* 0x020DC844 new user data and an empty list, for a new game */
void FriendRoster_Reset(void *roster)
{
    FriendRoster_Init(roster, 1);
    FriendRoster_ClearChanged(roster);
}

/* 0x020DC860 1 = the Wi-Fi user data of the list is good */
s32 FriendRoster_HasUserData(const FriendRoster *roster)
{
    return DWC_CheckUserData(roster->user);
}

/* 0x020DC86C makes new Wi-Fi user data and empties the list, if there is no good user data or if force is set. Answers 1 if it did */
s32 FriendRoster_Init(void *roster, s32 force)
{
    FriendRoster *r = roster;

    if (FriendRoster_HasUserData(r) == 1 && force == 0) {
        DWC_ReportUserData(r->user);
        return 0;
    }
    DWC_CreateUserData(r->user, WIFI_GAME_CODE);
    DWC_ReportUserData(r->user);
    MI_CpuFill8(r->friends, 0, sizeof(r->friends));
    MI_CpuFill8(r->names, 0, sizeof(r->names));
    r->changed = 0;
    MI_CpuFill8(r->unused, 0, sizeof(r->unused));
    return 1;
}

/* 0x020DC8F0 1 = this game was never connected to the Wi-Fi Connection, so there is no friend code yet */
s32 FriendRoster_HasNoProfile(void *roster)
{
    FriendRoster *r = roster;

    if (FriendRoster_HasUserData(r) == 0) {
        FriendRoster_Init(r, 0);
    }
    return DWC_CheckHasProfile(r->user) == 0;
}

/* 0x020DC928 1 = the user data belongs to this console, not to another one that the Game Card was in */
s32 FriendRoster_IsOwnConsole(void *roster)
{
    FriendRoster *r = roster;

    if (FriendRoster_HasUserData(r) == 0) {
        FriendRoster_Init(r, 0);
    }
    return DWC_CheckValidConsole(r->user) == 1;
}

/* 0x020DC960 1 = list or user data have changed, the game has to be saved */
s32 FriendRoster_IsChanged(void *roster)
{
    FriendRoster *r = roster;
    s32 dirty = DWC_CheckDirtyFlag(r->user);

    if (dirty == 0 && FriendRoster_HasUserData(r) == 0) {
        FriendRoster_Init(r, 0);
    }
    if (dirty == 1) {
        return 1;
    }
    return r->changed != 0;
}

/* 0x020DC9B0 the list counts as saved */
s32 FriendRoster_ClearChanged(void *roster)
{
    FriendRoster *r = roster;

    if (DWC_CheckDirtyFlag(r->user) == 0 && FriendRoster_HasUserData(r) == 0) {
        FriendRoster_Init(r, 0);
    }
    DWC_ClearDirtyFlag(r->user);
    r->changed = 0;
    return 1;
}

/* 0x020DC9F8 the own friend code, 0 = none yet */
unsigned long long FriendRoster_GetOwnCode(void *roster)
{
    FriendRoster *r = roster;

    if (FriendRoster_HasUserData(r) == 0) {
        FriendRoster_Init(r, 0);
    }
    return DWC_CreateFriendKey(r->user);
}

/* 0x020DCA24 data: FriendData, written; what another player adds to the own list (FriendRoster_Add) */
s32 FriendRoster_GetOwnData(void *roster, void *data)
{
    FriendRoster *r = roster;

    if (DWC_CheckDirtyFlag(r->user) == 0 && FriendRoster_HasUserData(r) == 0) {
        FriendRoster_Init(r, 0);
    }
    DWC_CreateExchangeToken(r->user, data);
    DWC_IsValidFriendData(data);
    return 1;
}

/* 0x020DCA74 number of friends */
s32 FriendRoster_Count(void *roster)
{
    FriendRoster *r = roster;

    return DWC_GetNumFriend(r->friends, MAX_FRIENDS);
}

/* 0x020DCA88 name: FriendName, written. Answers 0 if there is no such place */
s32 FriendRoster_GetName(void *roster, s32 place, void *name)
{
    FriendRoster *r = roster;

    if (name == 0) {
        return 0;
    }
    if (place < 0 || place >= MAX_FRIENDS) {
        return 0;
    }
    FriendName_Copy(&r->names[place], name);
    return 1;
}

/* 0x020DCAC8 answers 0 if this friend code can be added, else why not (FRIEND_CODE_OWN and its sisters) */
s32 FriendRoster_CheckCode(void *roster, unsigned long long code)
{
    unsigned long long own = FriendRoster_GetOwnCode(roster);
    FriendRoster *r = roster;
    FriendData data;
    s32 i;
    s32 count;

    if (own != 0 && code == own) {
        return FRIEND_CODE_OWN;
    }
    if (DWC_CheckFriendKey(r->user, code) == 0) {
        return FRIEND_CODE_WRONG;
    }
    count = 0;
    DWC_CreateFriendKeyToken(&data, code);
    if (DWC_IsValidFriendData(&data) == 0) {
        return FRIEND_DATA_INVALID;
    }
    for (i = 0; i < MAX_FRIENDS; i++) {
        if (DWC_IsValidFriendData(&r->friends[i]) != 0) {
            count++;
            if (DWC_IsEqualFriendData(&r->friends[i], &data) == 1) {
                return FRIEND_KNOWN;
            }
        }
    }
    if (count == MAX_FRIENDS) {
        return FRIEND_LIST_FULL;
    }
    return 0;
}

/* 0x020DCBB0 puts a friend into the first free place. name: FriendName or 0. Answers the place, or why not (FRIEND_KNOWN and its
 * sisters); a friend who is there already gets the new name */
s32 FriendRoster_Add(void *roster, FriendData data, void *name)
{
    FriendRoster *r = roster;
    s32 free = -1;
    s32 i;
    FriendData *friend;

    if (DWC_IsValidFriendData(&data) == 0) {
        return FRIEND_DATA_INVALID;
    }
    friend = r->friends;
    for (i = 0; i < MAX_FRIENDS; i++, friend++) {
        if (DWC_IsValidFriendData(friend) != 0) {
            if (DWC_IsEqualFriendData(friend, &data) == 1) {
                if (name != 0 && FriendName_IsEqual(*(FriendName *)name, r->names[i]) == 0) {
                    FriendName_Copy(name, &r->names[i]);
                    r->changed = 1;
                }
                return FRIEND_KNOWN;
            }
        } else if (free == -1) {
            free = i;
        }
    }
    if (free != -1) {
        MI_CpuCopy8(&data, &r->friends[free], sizeof(FriendData));
        if (name != 0) {
            FriendName_Copy(name, &r->names[free]);
        } else {
            MI_CpuFill8(&r->names[free], 0, sizeof(FriendName));
        }
        r->changed = 1;
        return free;
    }
    return FRIEND_LIST_FULL;
}

/* 0x020DCD58 the same with a friend code that the player has typed in */
s32 FriendRoster_AddByCode(void *roster, unsigned long long code, void *name)
{
    unsigned long long own = FriendRoster_GetOwnCode(roster);
    FriendData data;

    if (own != 0 && code == own) {
        return FRIEND_CODE_OWN;
    }
    if (DWC_CheckFriendKey(roster, code) == 0) {
        return FRIEND_CODE_WRONG;
    }
    DWC_CreateFriendKeyToken(&data, code);
    return FriendRoster_Add(roster, data, name);
}

/* 0x020DCDE4 takes a friend out, the ones behind move up. The loop counts in bytes: with friends[place] everywhere the compiler
 * computes place * sizeof(FriendData) once, the ROM does it for the first call (0x020DCE04) and again for the loop (0x020DCE1C) */
void FriendRoster_Remove(void *roster, s32 place)
{
    FriendRoster *r = roster;
    u8 *names;
    u8 *friends;
    u8 *friend;
    u8 *name;
    s32 next;

    if (place < 0 || place >= MAX_FRIENDS) {
        return;
    }
    DWC_DeleteBuddyFriendData(&r->friends[place]);
    if (place < MAX_FRIENDS - 1) {
        friends = (u8 *)r->friends;
        friend = friends + place * sizeof(FriendData);
        names = (u8 *)r->names;
        name = names + place * sizeof(FriendName);
        do {
            next = place + 1;
            MI_CpuCopy8(friends + next * sizeof(FriendData), friend, sizeof(FriendData));
            MI_CpuCopy8(names + next * sizeof(FriendName), name, sizeof(FriendName));
            place++;
            friend += sizeof(FriendData);
            name += sizeof(FriendName);
        } while (place < MAX_FRIENDS - 1);
    }
    DWC_DeleteBuddyFriendData((u8 *)r->friends + place * sizeof(FriendData));
    MI_CpuFill8((u8 *)r->names + place * sizeof(FriendName), 0, sizeof(FriendName));
    r->changed = 1;
}

/* 0x020DCE94 answers FRIEND_KIND_, -1 = no such place. The case numbers are DWC_FRIENDDATA_ of the library */
s32 FriendRoster_GetKind(void *roster, s32 place)
{
    FriendRoster *r = roster;
    s32 kind = -1;

    if (place < 0 || place >= MAX_FRIENDS) {
        return -1;
    }
    switch (DWC_GetFriendDataType(&r->friends[place])) {
    case FRIEND_KIND_NONE:
        kind = FRIEND_KIND_NONE;
        break;
    case FRIEND_KIND_LOGIN_ID:
        kind = FRIEND_KIND_LOGIN_ID;
        break;
    case FRIEND_KIND_FRIEND_CODE:
        kind = FRIEND_KIND_FRIEND_CODE;
        break;
    case FRIEND_KIND_PROFILE_ID:
        if (DWC_IsBuddyFriendData(&r->friends[place]) != 0) {
            kind = FRIEND_KIND_MUTUAL;
        } else {
            kind = FRIEND_KIND_PROFILE_ID;
        }
        break;
    }
    return kind;
}

/* 0x020DCF18 closes the gaps in the list and takes the player's own entry out.
 * ERROR OF THE ORIGINAL: the inner loop tests entry i again and not entry k (the ROM hands over the same register, 0x020DCFB4),
 * and i is free there, so no entry is ever moved. */
void FriendRoster_CloseGaps(void *roster)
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

    friend = r->friends;
    name = r->names;
    for (i = 0; i < MAX_FRIENDS; i++, friend++, name++) {
        if (DWC_IsValidFriendData(friend) == 0) {
            MI_CpuFill8(name, 0, sizeof(FriendName));
        }
    }
    done = 0;
    i = 0; /* the ROM sets i before the pointers */
    dstName = r->names;
    test = r->friends;
    dst = r->friends;
    friends = r->friends;
    while (i < MAX_FRIENDS && !done) {
        if (DWC_IsValidFriendData(test) == 0) {
            for (k = i + 1; k < MAX_FRIENDS; k++) {
                if (DWC_IsValidFriendData(test) == 1) {
                    MI_CpuCopy8(&friends[k], dst, sizeof(FriendData));
                    name = &r->names[k];
                    MI_CpuCopy8(name, dstName, sizeof(FriendName));
                    MI_CpuFill8(name, 0, sizeof(FriendName));
                    r->changed = 1;
                    k = MAX_FRIENDS + 1; /* found one: leaves the loop */
                }
            }
            if (k == MAX_FRIENDS) {
                done = 1;
            }
        }
        test++;
        dst++;
        dstName++;
        i++;
    }
    FriendRoster_GetOwnData(r, &own);
    for (i = 0; i < MAX_FRIENDS; i++) {
        if (DWC_IsEqualFriendData(&r->friends[i], &own) == 1) {
            FriendRoster_Remove(r, i);
            i = MAX_FRIENDS; /* leaves the loop */
            r->changed = 1;
        }
    }
}

/* ---- functions: names of the players ---- */

/* 0x020DD0AC fills name. text: Unicode letters, up to 7; version: 0x10 + VERSION_ */
void FriendName_Set(FriendName *name, const void *text, u8 length, u8 version)
{
    MI_CpuFill8(name, 0, sizeof(FriendName));
    if (length > FRIEND_NAME_LENGTH) {
        length = FRIEND_NAME_LENGTH;
    }
    name->version = version;
    name->length = length;
    if (name->length != 0) {
        MI_CpuCopy8(text, name->text, name->length * 2);
    }
}

/* 0x020DD0F8 both FriendName */
void FriendName_Copy(const void *src, void *dst)
{
    MI_CpuCopy8(src, dst, sizeof(FriendName));
}

/* 0x020DD108 1 = same letters and same version of the game */
s32 FriendName_IsEqual(FriendName a, FriendName b)
{
    s32 i;

    if (a.length != b.length) {
        return 0;
    }
    if (a.version != b.version) {
        return 0;
    }
    for (i = 0; i < a.length; i++) {
        if (a.text[i] != b.text[i]) {
            return 0;
        }
    }
    return 1;
}

/* ---- functions: the buffer of a session for the blocks that come in ---- */

/* 0x020DD19C makes the buffer of a WirelessState; an older one goes away */
void SessionBuffer_Create(void *state, u32 size)
{
    WirelessState *s = state;

    if (s->buffer != 0) {
        SessionBuffer_Delete(s);
    }
    s->bufferSize = size;
    if (s->bufferSize > 0) {
        s->buffer = HeapAlloc(s->bufferSize, 4);
    }
}

/* 0x020DD21C frees the buffer of a WirelessState */
void SessionBuffer_Delete(void *state)
{
    WirelessState *s = state;

    if (s->buffer != 0) {
        HeapFree(s->buffer);
        s->buffer = 0;
        s->bufferSize = 0;
    }
}

/* 0x020DD25C the received data */
void *SessionBuffer_Get(void *state)
{
    WirelessState *s = state;

    return s->buffer;
}

/* 0x020DD264 bytes in that buffer */
s32 SessionBuffer_GetSize(void *state)
{
    WirelessState *s = state;

    return s->bufferSize;
}
