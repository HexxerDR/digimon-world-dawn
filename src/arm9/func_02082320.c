#include "types.h"

typedef struct Node {
    s32 f0;
    struct Node *prev;
    struct Node *next;
    s32 f0c;
    s32 f10;
    s32 serial;
    u16 key;
} Node;

extern Node *sub_0208246c(void);
extern void sub_02006fdc(void);
extern Node **g_arm9_02129198;
extern u8 g_arm9_021EE34C[];
extern s32 data_021EE200[];

void func_arm9_02082320(s32 value, u16 key)
{
    Node *head;
    Node *obj;
    Node **top;

    head = sub_0208246c();
    if ((u8 *)g_arm9_02129198 == g_arm9_021EE34C) {
        sub_02006fdc();
    }
    top = g_arm9_02129198;
    obj = *top;
    *top = NULL;
    g_arm9_02129198++;

    obj->f0 = value;
    obj->key = key;
    {
        s32 n = data_021EE200[2];
        data_021EE200[2] = n + 1;
        obj->serial = n;
    }
    if (data_021EE200[2] == 0) {
        data_021EE200[2] = 2;
    }

    for (;;) {
        if (head->key > key) {
            obj->next = head;
            obj->prev = head->prev;
            head->prev->next = obj;
            head->prev = obj;
            return;
        }
        head = head->next;
    }
}
