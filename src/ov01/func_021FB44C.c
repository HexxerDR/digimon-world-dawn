#include "types.h"

extern s16 DAT_02207692[];
extern void *DAT_0220DEC8[][16];
extern void *DAT_0220B688[][16];
extern s32 DAT_0218EA0C;
extern s16 DAT_02208E78[][8];
extern s16 DAT_02208468[][8];
extern s8 DAT_0221A8AC[];
extern s8 DAT_0221A808[];
extern s16 DAT_02207B9A[];
extern void *DAT_02210708[][32];
extern void *DAT_02215788[][32];
extern s16 DAT_02207A58[];
extern void *DAT_022081E4[];
extern s16 DAT_02207550[];
extern void *DAT_02207CDC[];
extern void *DAT_02207F60[];
extern u16 DAT_02207916[];
extern u16 DAT_022077D4[];

void sub_020807cc(void);
void sub_020c6d28(s32, void *);
void sub_0204b934(u8, u16);
void sub_0204b99c(u8, u16);

void func_ov01_021FB44C(s32 id)
{
    s32 i;
    void *block;

    DAT_02207692[id]--;
    if (DAT_02207692[id] <= 0) {
        DAT_02207692[id] = 0;
        for (i = 0; i < 16; i++) {
            if (DAT_0220B688[id][i] != 0) {
                block = DAT_0220DEC8[id][i];
                if (block != 0) {
                    sub_020807cc();
                }
                sub_020c6d28(DAT_0218EA0C, block);
                DAT_0220DEC8[id][i] = 0;
                DAT_0220B688[id][i] = 0;
            }
        }
        if (DAT_0220B688[id][0] == 0) {
            for (i = 0; i < 8; i++) {
                sub_0204b934(0, DAT_02208E78[id][i]);
                sub_0204b99c(0, DAT_02208468[id][i]);
                DAT_02208E78[id][i] = -1;
                DAT_02208468[id][i] = -1;
            }
            DAT_0221A8AC[id] = -1;
            DAT_0221A808[id] = -1;
        }
    }
    DAT_02207B9A[id]--;
    if (DAT_02207B9A[id] <= 0) {
        DAT_02207B9A[id] = 0;
        for (i = 0; i < 32; i++) {
            if (DAT_02215788[id][i] != 0) {
                block = DAT_02210708[id][i];
                if (block != 0) {
                    sub_020807cc();
                }
                sub_020c6d28(DAT_0218EA0C, block);
                DAT_02210708[id][i] = 0;
                DAT_02215788[id][i] = 0;
            }
        }
    }
    DAT_02207A58[id]--;
    if (DAT_02207A58[id] <= 0) {
        DAT_02207A58[id] = 0;
        block = DAT_022081E4[id];
        if (block != 0) {
            if (block != 0) {       /* tested twice in the ROM (beq; beq) */
                sub_020807cc();
            }
            sub_020c6d28(DAT_0218EA0C, block);
            DAT_022081E4[id] = 0;
        }
    }
    DAT_02207550[id]--;
    if (DAT_02207550[id] <= 0) {
        DAT_02207550[id] = 0;
        if (DAT_02207CDC[id] != 0) {
            block = DAT_02207F60[id];
            if (block != 0) {
                sub_020807cc();
            }
            sub_020c6d28(DAT_0218EA0C, block);
            DAT_02207F60[id] = 0;
            DAT_02207CDC[id] = 0;
            DAT_02207916[id] = -1;
            DAT_022077D4[id] = -1;
        }
    }
}
