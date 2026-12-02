#include <stdio.h>
#include <stdbool.h>
//#include <colors.h>
#include <stdlib.h>
#include <string.h>
#include "inc/rng.h"
#include "inc/world.h"

#define WOLF_ID  7
#define SHEEP_ID 8

// neeed functions to draw wolf, sheep and plant
static World _world;

void init_world(World* w,uint32_t seed) {
    memset(w, 0, sizeof(World));

    for(int y = 0; y < WORLD_HEIGH + 2; ++y) {
        for(int x = 0; x < WORLD_WIDTH + 2; ++x) {
            Cell* c = &w->cells[y][x];
            c->ent = -1;
            c->wall = (x == 0 || y == 0 || y == WORLD_HEIGH + 1 || x == WORLD_WIDTH + 1);
        }
    }

    w->nfree = 0;
    for(int i = MAX_ENTS - 1; i >= 0; i--) {
        w->freelist[w->nfree++] = i;
    }

    w->rng  = rng_seed(seed);
    w->tick = 0;
}

int32_t world_spawn(World *w, uint8_t kind, int x, int y, int16_t energy) {
    if(w->nfree == 0 || w->cells[y][x].wall || w->cells[y][x].ent != -1)
        return -1;

    Cell* new = &w->cells[y][x];
    if(new->wall || new->ent != -1)
        return -1;

    int32_t id = w->freelist[--w->nfree];
    new->ent = id;

    Entity* ent = &w->ents[id];

    ent->age = 0;
    ent->energy = energy;
    ent->kind = kind;
    ent->x = x;
    ent->y = y;
    ent->alive = 1;

    return id;
}

void world_kill(World* w, int32_t id) {
    if(id < 0 || !w || id >= MAX_ENTS)
        return;

    Entity* e = &w->ents[id];
    if(!e->alive)
        return;

    w->cells[e->y][e->x].ent = -1;
    e->alive = 0;
    w->freelist[w->nfree++] = id;
}


int main() {
    //set_color(_DarkerCrust, _LigthGreen);
    //cli_clear();

    init_world(&_world, 67);

    uint32_t a = world_spawn(&_world, SHEEP_ID, 1, 2, 100);
    uint32_t b = world_spawn(&_world, SHEEP_ID, 1, 1, 100);
    uint32_t c = world_spawn(&_world, SHEEP_ID, 3, 2, 9);

    for(int y = 0; y < WORLD_HEIGH + 2; ++y) {
        for(int x = 0; x < WORLD_WIDTH + 2; ++x) {
   ///         printf("%3d", _world.cells[y][x].ent);
        }
      //  putchar('\n');
    }


    return 0;
}
