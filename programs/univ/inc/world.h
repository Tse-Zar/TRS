#ifndef WORLD_H
#define WORLD_H

#include <stdint.h>

/* --- main world rules --- */
#define WORLD_WIDTH  8 //0
#define WORLD_HEIGH  2 //5
#define MAX_ENTS     10 //24
#define TIKS_PER_DAY 24

/* --- grass rules --- */
#define GRASS_MAX     3 //0
#define GRASS_GROW_UP 12
#define GRASS_INIT_CH 150

typedef struct {
    uint8_t  wall;
    uint8_t  grass;
    int32_t ent;
} Cell;

typedef struct {
    uint8_t  kind;
    uint8_t  alive;
    uint16_t x, y;
    int16_t energy;
    uint16_t age;
} Entity;

typedef struct {
    Cell     cells[WORLD_HEIGH + 2][WORLD_WIDTH + 2];
    Entity   ents[MAX_ENTS];
    int32_t  freelist[MAX_ENTS];
    int      nfree;
    uint64_t tick;
    uint32_t rng;
} World;

#endif //WORLD_H
