/* Random numbers (rand.c of CodeWarrior's C library, compiled with -ipa file).
 * Public code: fossil-fighters, libs/msl/src/rand.c; srand 0201C6D0 added after the pokebw2 project (lib/msl/src/rand.c). */
#include <stdlib.h>

static unsigned long random_next = 1;

int rand(void) {
    random_next = random_next * 1103515245 + 12345;
    return (random_next >> 16) & 0x7FFF;
}

void srand(unsigned int seed) {
    random_next = seed;
}
