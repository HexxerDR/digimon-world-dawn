/* The locks of the C library (critical regions for the NITRO, CodeWarrior's C library), data only.
 * Public code: pokebw2, lib/msl/src/critical_regions_nitro.c (the same three objects in the same order), written with the types
 * of the fossil-fighters headers, which the other files of the C library use here. */
#include <critical_regions.h>

OSMutex __cs[num_critical_regions];
int __cs_id[num_critical_regions];
int __cs_ref[num_critical_regions];
