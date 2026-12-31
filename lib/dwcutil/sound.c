/* ov03_02244d20: the sound of the Wi-Fi setup screen (sound.c of Nintendo's DWC utility). Our own C.
 * Definitions from the last address to the first: the compiler puts them out in reverse order. */
#include "types.h"
#include "shared/arm9_lib_f.h"
#include "shared/arm9_lib_g.h"
#include "ov03_util.h"
#include "ov03_w5o15.h"

typedef struct {
    u8 archive[0x90]; /* NNSSndArc */
    void *handle; /* 0x90: NNSSndHandle */
    void *data; /* 0x94 */
    Ov03Task *task; /* 0x98 */
} Ov03Sound;

Ov03Sound *data_02253B54;

void func_ov03_02244D20(Ov03Task *task, void *arg);

/* 0x02244DE4 DWCi_SNDlInit */
void func_ov03_02244DE4(void)
{
    u32 size;

    data_02253B54 = func_ov03_0224BB48(sizeof(Ov03Sound), 4);
    data_02253B54->data = func_ov03_02249F1C("sound/sound_data.sdat.l", &size, 32);
    sub_020c2a5c();
    sub_020c4018(data_02253B54->archive, data_02253B54->data);
    sub_020c5538(0);
    sub_020c33e4(&data_02253B54->handle);
    data_02253B54->task = func_ov03_0224CD08(0, func_ov03_02244D20, 0, 200);
}

/* 0x02244DB4 DWCi_SNDlEnd */
void func_ov03_02244DB4(void)
{
    func_ov03_0224CC54(0, data_02253B54->task);
    func_ov03_0224BAD4(&data_02253B54);
}

/* 0x02244D90 DWCi_SNDlPlay */
void func_ov03_02244D90(s32 seq)
{
    sub_020c544c(&data_02253B54->handle, 0, seq);
}

/* 0x02244D70 DWCi_SNDlSetVolume */
void func_ov03_02244D70(s32 volume)
{
    sub_020c33bc(&data_02253B54->handle, volume);
}

/* 0x02244D4C DWCi_SNDlSetPitch */
void func_ov03_02244D4C(s32 tracks, s32 pitch)
{
    sub_020c334c(&data_02253B54->handle, tracks, pitch);
}

/* 0x02244D2C DWCi_SNDlStop */
void func_ov03_02244D2C(void)
{
    sub_020c3454(&data_02253B54->handle, 0);
}

/* 0x02244D20 the task that keeps the sound running */
void func_ov03_02244D20(Ov03Task *task, void *arg)
{
    sub_020c2a28();
}
