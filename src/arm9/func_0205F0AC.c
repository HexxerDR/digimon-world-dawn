#include "types.h"
#include "arm9_cb.h"

typedef struct { s32 a; s16 b; s16 pad; s32 c; } E_0205F0AC;
extern E_0205F0AC data_02139854[];
extern s32 sub_0205effc(s32);
extern void sub_0205f960(void);

E_0205F0AC *func_arm9_0205F0AC(s16 v)
{
    E_0205F0AC *t = data_02139854;
    s32 i = sub_0205effc(v);
    if (i == -1) {
        return 0;
    }
    t[i].a = sub_0202e9d0(i);
    t[i].b = v;
    t[i].c = 0;
    sub_0205f960();
    return &t[i];
}
