/* ov03_02234070: message files of the Wi-Fi setup screen (message.c of Nintendo's DWC utility): up to 8 open at a time.
 * Our own C. Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "ov03_util.h"

typedef struct {
    u32 magic; /* "INF1" */
    u32 size;
    u16 count;
    u16 entrySize;
    u32 unk0c;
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

Ov03MsgWork *data_02253A70;

/* 0x02234170 DWCi_MSGlInit */
void func_ov03_02234170(void)
{
    data_02253A70 = func_ov03_0224BB48(sizeof(Ov03MsgWork), 4);
    data_02253A70->freeMsgs = func_ov03_0224AB98(8, data_02253A70->msgs, sizeof(Ov03Msg));
}

/* 0x0223415C DWCi_MSGlEnd */
void func_ov03_0223415C(void)
{
    func_ov03_0224BAD4(&data_02253A70);
}

/* 0x022340F8 DWCi_MSGlRead */
Ov03Msg *func_ov03_022340F8(const char *path)
{
    u32 size;
    Ov03MsgInfo *info;
    Ov03Msg *msg = func_ov03_0224AABC(data_02253A70->freeMsgs);

    msg->file = func_ov03_02249F1C(path, &size, 4);
    info = &((Ov03MsgFile *)msg->file)->info;
    msg->offsets = info->offsets;
    msg->text = (u8 *)info + info->size + 8;
    return msg;
}

/* 0x022340CC DWCi_MSGlRelease */
void func_ov03_022340CC(Ov03Msg *msg)
{
    func_ov03_02249EE0(msg->file);
    func_ov03_0224AB14(data_02253A70->freeMsgs, msg);
}

/* 0x022340AC DWCi_MSGlGet */
u16 *func_ov03_022340AC(Ov03Msg *msg, s32 index)
{
    return (u16 *)(msg->text + msg->offsets[index & 0xffff]);
}

/* 0x02234070 DWCi_MSGlGetEx */
u16 *func_ov03_02234070(Ov03Msg *msg, s32 index, s32 slot, s32 value)
{
    u16 *str = (u16 *)(msg->text + msg->offsets[index & 0xffff]);

    if (slot >= 0) {
        str[slot] = value + '0';
    }
    return str;
}
