/* The DigiLab: its PC (DNA Digivolution), its texts, and the list for making Digimon out of scan data. */
#ifndef SHARED_DIGILAB_H
#define SHARED_DIGILAB_H
#include "types.h"

struct DigiLabTask;
struct DigimonData;

/* ---- types ---- */

/* A table of texts, as in digimon_tables.h */
typedef struct {
    u32 offset[79];
    u16 text[1427];
} DigiLabTexts;

/* ---- variables ---- */

extern const DigiLabTexts gDigiLabTexts __attribute__((aligned(4)));

/* ---- functions, by the file that defines them ---- */

/* digilab/digilab.c */
/* The DigiLab PC; task: its work area */
void DigiLab_Start(struct DigiLabTask *task);
void DigiLab_End(struct DigiLabTask *task);
void DigiLab_Run(struct DigiLabTask *task);

/* digilab/digiconvert_list.c */
u8 DigiconvertList_IsClosed(void);
void DigiconvertList_Start(void);

/* digilab/dna_armor_rules.c */
s32 AptitudeDna_IsPossible(struct DigimonData *digimon, struct DigimonData *partner);
void AptitudeDna_Apply(struct DigimonData *digimon, struct DigimonData *partner);
s32 DnaDigivolve_FindResult(struct DigimonData *digimon, struct DigimonData *partner); /* a species or SPECIES_NONE */
void DnaDigivolve_Apply(struct DigimonData *digimon, struct DigimonData *partner, s32 species);
s32 ArmorDigivolve_FindResult(struct DigimonData *digimon, u16 digiEgg);
s32 ArmorDigivolve_FindDegenerateResult(struct DigimonData *digimon);

#endif
