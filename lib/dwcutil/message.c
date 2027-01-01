/* message.c (ov03, 0x02234070): message files of the Wi-Fi setup screen (message.c of Nintendo's DWC utility): up to 8 open at a time.
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

typedef struct {
    u32 magic; /* "INF1" */
    u32 size;
    u16 count;
    u16 entrySize;
    u32 unusedC; /* nobody reads it */
    u32 offsets[1];
} Ov03MsgInfo;

typedef struct {
    u8 header[0x20];
    Ov03MsgInfo info; /* the block of the text follows it */
} Ov03MsgFile;

typedef struct {
    Ov03Msg msgs[8];
    Ov03Stack *freeMsgs; /* 0x60 */
} Ov03MsgWork;

/* 0x02253A70 */
Ov03MsgWork *MemMsg;

/* 0x02234170 DWCi_MSGlInit */
void DWCi_MSGlInit(void)
{
    MemMsg = DWCi_HEAPlAlloc(sizeof(Ov03MsgWork), 4);
    MemMsg->freeMsgs = DWCi_QUElFormEx(8, MemMsg->msgs, sizeof(Ov03Msg));
}

/* 0x0223415C DWCi_MSGlEnd */
void DWCi_MSGlEnd(void)
{
    DWCi_HEAPlFree_(&MemMsg);
}

/* 0x022340F8 DWCi_MSGlRead */
Ov03Msg *DWCi_MSGlRead(const char *path)
{
    u32 size;
    Ov03MsgInfo *info;
    Ov03Msg *msg = DWCi_QUElPopBack(MemMsg->freeMsgs);

    msg->file = DWCi_ARClReadEx(path, &size, 4);
    info = &((Ov03MsgFile *)msg->file)->info;
    msg->offsets = info->offsets;
    msg->text = (u8 *)info + info->size + 8;
    return msg;
}

/* 0x022340CC DWCi_MSGlRelease */
void DWCi_MSGlRelease(Ov03Msg *msg)
{
    DWCi_ARClRelease(msg->file);
    DWCi_QUElPushBack(MemMsg->freeMsgs, msg);
}

/* 0x022340AC DWCi_MSGlGet */
u16 *DWCi_MSGlGet(Ov03Msg *msg, s32 index)
{
    return (u16 *)(msg->text + msg->offsets[index & 0xffff]);
}

/* 0x02234070 DWCi_MSGlGetEx */
u16 *DWCi_MSGlGetEx(Ov03Msg *msg, s32 index, s32 slot, s32 value)
{
    u16 *str = (u16 *)(msg->text + msg->offsets[index & 0xffff]);

    if (slot >= 0) {
        str[slot] = value + '0';
    }
    return str;
}
