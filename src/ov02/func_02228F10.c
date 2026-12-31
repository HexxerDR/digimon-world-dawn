#include "types.h"
#include "ov02_a.h"

/* 0x02228F10: work out the formation icons from each column's neighbours (row[i] = fighter index or -1).
   Partial: only the loop counter and the row+i pointer swap registers (r8/sb). */
void func_ov02_02228F10(s8 *row) {
    long i;
    for (i = 0; i < 5; i++) {
        g_Battle->icons[i][0].id = g_Battle->icons[i][1].id = 0;
        g_Battle->icons[i][0].unk1 = g_Battle->icons[i][1].unk1 = 0;
        if (row[i] != -1) {
            if (i > 0 && row[i - 1] != -1) {
                FighterCore *c = &g_Battle->fighters[row[i - 1]].core;
                if (c->hp > 0) {
                    u8 *base = GetBaseDigimonData(c->species);
                    g_Battle->icons[i][0].id = func_02054DF8(base[0x2C]);
                    g_Battle->icons[i][0].unk1 = TraitEffectValue(base[0x2C], 0);
                }
            }
            if (i < 4 && row[i + 1] != -1) {
                FighterCore *c = &g_Battle->fighters[row[i + 1]].core;
                if (c->hp > 0) {
                    u8 *base = GetBaseDigimonData(c->species);
                    g_Battle->icons[i][1].id = func_02054DF8(base[0x2C]);
                    g_Battle->icons[i][1].unk1 = TraitEffectValue(base[0x2C], 0);
                }
            }
        }
    }
}
