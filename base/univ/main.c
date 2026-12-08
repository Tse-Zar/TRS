/*
    ======================================
    = TSEZAR TSEZAR TSEZAR TSEZAR TSEZAR =
    ======================================
    = UNIV :: predator-prey-grass ------- =
    =  wolf / sheep / grass ecosystem   =
    ======================================
*/

#include <colors.h>
#include <stdbool.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

enum { W = 60, H = 18, N = W * H };
enum { DAY_FROM = 6, DAY_TO = 20 };

enum {
  GRASS_REGROW = 16,
  GRASS_CAP_PCT = 70,
  GRASS_INIT_PCT = 40,
  SHEEP_INIT = 30,
  WOLF_INIT = 10,
  SHEEP_START_E = 24,
  WOLF_START_E = 26,
  GRASS_ENERGY = 6,
  SHEEP_ENERGY = 14,
  SHEEP_REPRO = 60,
  WOLF_REPRO = 48,
  SHEEP_CROWD = 2,
  WOLF_CROWD = 1,
  WOLF_SATIETY = 8,
};
#define GRASS_SPREAD_DAY_PCT 25
#define GRASS_SPREAD_NIGHT_PCT 5

#define TICK_MS 60
#define BG _DarkerCrust
#define _Dirt 0x635147
#ifndef FIXED_SEED
#define FIXED_SEED 0
#endif

typedef enum { EMPTY, GRASS, SHEEP, WOLF, DIRT } Type;
typedef struct {
  uint8_t type;
  int16_t energy;
  uint32_t stamp;
  uint8_t satiety;
  uint8_t root;
} Cell;

static Cell grid[N];
static int grassland;
static uint32_t tick;
static char border[W + 3];

static uint64_t rng;
static uint64_t splitmix64(uint64_t *s) {
  uint64_t z = (*s += 0x9E3779B97F4A7C15ULL);
  z = (z ^ (z >> 30)) * 0xBF58476D1CE4E5B9ULL;
  z = (z ^ (z >> 27)) * 0x94D049BB133111EBULL;
  return z ^ (z >> 31);
}
static uint64_t rnd(void) {
  uint64_t x = rng;
  x ^= x >> 12;
  x ^= x << 25;
  x ^= x >> 27;
  rng = x;
  return x * 2685821657736338717ULL;
}
static unsigned rb(unsigned n) {
  uint64_t t = (0ULL - n) % n, r;
  do {
    r = rnd();
  } while (r < t);
  return (unsigned)(r % n);
}
static void rng_seed(uint64_t s) {
  rng = splitmix64(&s);
  if (!rng)
    rng = 1;
  for (int i = 0; i < 8; i++)
    rnd();
}

static int neighbors(int i, int out[8]) {
  int x = i % W, y = i / W, n = 0;
  for (int dy = -1; dy <= 1; dy++)
    for (int dx = -1; dx <= 1; dx++) {
      if (!dx && !dy)
        continue;
      int nx = x + dx, ny = y + dy;
      if (nx >= 0 && nx < W && ny >= 0 && ny < H)
        out[n++] = ny * W + nx;
    }
  return n;
}
static bool wolf_near(int i) {
  int nb[8];
  int n = neighbors(i, nb);
  for (int k = 0; k < n; k++)
    if (grid[nb[k]].type == WOLF)
      return true;
  return false;
}

static void init_world(void) {
  memset(grid, 0, sizeof grid);
  int idx[N];
  for (int i = 0; i < N; i++)
    idx[i] = i;
  for (int i = N - 1; i > 0; i--) {
    int j = (int)rb((unsigned)i + 1);
    int t = idx[i];
    idx[i] = idx[j];
    idx[j] = t;
  }
  int k = 0;
  for (int i = 0; i < SHEEP_INIT; i++) {
    grid[idx[k]].type = SHEEP;
    grid[idx[k]].energy = SHEEP_START_E;
    k++;
  }
  for (int i = 0; i < WOLF_INIT; i++) {
    grid[idx[k]].type = WOLF;
    grid[idx[k]].energy = WOLF_START_E;
    k++;
  }
  int gc = N * GRASS_INIT_PCT / 100;
  for (int i = 0; i < gc; i++) {
    grid[idx[k]].type = GRASS;
    grid[idx[k]].root = 1;
    k++;
  }
  grassland = gc;
  tick = 0;

  border[0] = '+';
  for (int x = 0; x < W; x++)
    border[x + 1] = '-';
  border[W + 1] = '+';
  border[W + 2] = '\0';
}

static void step(int hour) {
  tick++;
  bool daytime = hour >= DAY_FROM && hour < DAY_TO;
  int q = daytime ? GRASS_SPREAD_DAY_PCT : GRASS_SPREAD_NIGHT_PCT;
  int gmax = N * GRASS_CAP_PCT / 100;

  for (int i = 0; i < N; i++) {
    if (grid[i].type == DIRT) {
      if (--grid[i].energy <= 0) {
        grid[i].type = GRASS;
        grid[i].root = 1;
        grid[i].stamp = tick;
      }
    } else if (grid[i].type == GRASS && grid[i].stamp != tick &&
               grassland < gmax && rb(100) < (unsigned)q) {
      int nb[8];
      int nnb = neighbors(i, nb);
      int j = nb[rb((unsigned)nnb)];
      if (grid[j].type == EMPTY) {
        grid[j].type = GRASS;
        grid[j].root = 1;
        grid[j].stamp = tick;
        grassland++;
      }
    }
  }
  {
    int i = (int)rb(N);
    if (grid[i].type == EMPTY && grassland < gmax) {
      grid[i].type = GRASS;
      grid[i].root = 1;
      grid[i].stamp = tick;
      grassland++;
    }
  }

  int list[N], n = 0;
  for (int i = 0; i < N; i++)
    if (grid[i].type == SHEEP || grid[i].type == WOLF)
      list[n++] = i;
  for (int i = n - 1; i > 0; i--) {
    int j = (int)rb((unsigned)i + 1);
    int t = list[i];
    list[i] = list[j];
    list[j] = t;
  }

  for (int li = 0; li < n; li++) {
    int i = list[li];
    Cell *c = &grid[i];
    if ((c->type != SHEEP && c->type != WOLF) || c->stamp == tick)
      continue;
    int dest = -1, crowd = 0;
    int nb[8];
    int nnb = neighbors(i, nb);

    if (c->type == SHEEP) {
      bool wa = false;
      for (int k = 0; k < nnb; k++) {
        int j = nb[k];
        if (grid[j].type == WOLF)
          wa = true;
        if (grid[j].type == SHEEP)
          crowd++;
      }
      if (wa) {
        int best = -1, cnt = 0;
        for (int k = 0; k < nnb; k++) {
          int j = nb[k];
          uint8_t t = grid[j].type;
          if (t != EMPTY && t != GRASS)
            continue;
          int score = 2 * !wolf_near(j) + (t == GRASS);
          if (score > best) {
            best = score;
            dest = j;
            cnt = 1;
          } else if (score == best) {
            cnt++;
            if (rb((unsigned)cnt) == 0)
              dest = j;
          }
        }
      } else {
        int gr = -1, em = -1, ng = 0, ne = 0;
        for (int k = 0; k < nnb; k++) {
          int j = nb[k];
          uint8_t t = grid[j].type;
          if (t == GRASS) {
            ng++;
            if (rb((unsigned)ng) == 0)
              gr = j;
          } else if (t == EMPTY) {
            ne++;
            if (rb((unsigned)ne) == 0)
              em = j;
          }
        }
        dest = gr >= 0 ? gr : em;
      }
      if (dest >= 0 && grid[dest].type == GRASS)
        c->energy += GRASS_ENERGY;
    } else {
      if (c->satiety)
        c->satiety--;
      int pr = -1, np = 0, em = -1, ne = 0;
      for (int k = 0; k < nnb; k++) {
        int j = nb[k];
        uint8_t t = grid[j].type;
        if (t == SHEEP && !c->satiety) {
          np++;
          if (rb((unsigned)np) == 0)
            pr = j;
        } else if (t == WOLF)
          crowd++;
        else if (t == EMPTY || t == GRASS) {
          ne++;
          if (rb((unsigned)ne) == 0)
            em = j;
        }
      }
      if (pr >= 0) {
        dest = pr;
        c->energy += SHEEP_ENERGY;
        c->satiety = WOLF_SATIETY;
      } else
        dest = em;
    }

    c->energy--;
    if (c->energy <= 0) {
      if (c->root) {
        c->type = DIRT;
        c->energy = GRASS_REGROW;
        c->root = 0;
      } else {
        c->type = EMPTY;
        c->energy = 0;
      }
      c->satiety = 0;
      c->stamp = tick;
      continue;
    }
    c->stamp = tick;

    if (dest >= 0) {
      int T = c->type == WOLF ? WOLF_REPRO : SHEEP_REPRO;
      int K = c->type == WOLF ? WOLF_CROWD : SHEEP_CROWD;
      uint8_t dr = grid[dest].root;
      if (c->energy >= T && crowd < K) {
        int half = c->energy / 2;
        Cell child = *c;
        child.energy = (int16_t)half;
        c->energy = (int16_t)(c->energy - half);
        grid[dest] = child;
        grid[dest].root = dr;
      } else {
        Cell mv = *c;
        if (c->root) {
          c->type = DIRT;
          c->energy = GRASS_REGROW;
          c->root = 0;
        } else {
          c->type = EMPTY;
          c->energy = 0;
        }
        c->satiety = 0;
        grid[dest] = mv;
        grid[dest].root = dr;
      }
    }
  }
}

typedef struct {
  int grass, dirt, sheep, wolf;
} Stats;
static Stats stats(void) {
  Stats s = {0, 0, 0, 0};
  for (int i = 0; i < N; i++) {
    switch (grid[i].type) {
    case GRASS:
      s.grass++;
      break;
    case DIRT:
      s.dirt++;
      break;
    case SHEEP:
      s.sheep++;
      break;
    case WOLF:
      s.wolf++;
      break;
    default:
      break;
    }
  }
  return s;
}

static void print_num(unsigned v, int width) {
  char b[12];
  int i = 11;
  b[i] = '\0';
  do {
    b[--i] = (char)('0' + v % 10);
    v /= 10;
  } while (v);
  while (11 - i < width)
    b[--i] = ' ';
  printf(&b[i]);
}
static void print_hh(unsigned v) {
  char b[3];
  b[0] = (char)('0' + (v / 10) % 10);
  b[1] = (char)('0' + v % 10);
  b[2] = '\0';
  printf(b);
}
static void print_u64(uint64_t v) {
  char b[21];
  int i = 20;
  b[i--] = '\0';
  do {
    b[i--] = (char)('0' + v % 10);
    v /= 10;
  } while (v);
  printf(&b[i + 1]);
}

static unsigned long long last_fg;
static void put_cell(uint8_t t) {
  unsigned long long fg;
  char ch;
  switch (t) {
  case GRASS:
    fg = _Green;
    ch = '.';
    break;
  case DIRT:
    fg = _Dirt;
    ch = ',';
    break;
  case SHEEP:
    fg = _PureWhite;
    ch = 'O';
    break;
  case WOLF:
    fg = _Red;
    ch = 'W';
    break;
  default:
    printf(" ");
    return;
  }
  if (fg != last_fg) {
    set_color(fg, BG);
    last_fg = fg;
  }
  char s[2] = {ch, '\0'};
  printf(s);
}
static void render(int day, int hour, Stats st, uint64_t seed, bool dead) {
  last_fg = ~0ULL;
  set_crsr(1, 1);
  printf("\r");
  for (int y = 0; y < H; y++) {
    set_color(_Yantar, BG);
    last_fg = _Yantar;
    printf("|");
    for (int x = 0; x < W; x++)
      put_cell(grid[y * W + x].type);
    set_color(_Yantar, BG);
    last_fg = _Yantar;
    printf("|\n");
  }
  set_color(_Yantar, BG);
  printf(border);
  printf("\n");

  bool daytime = hour >= DAY_FROM && hour < DAY_TO;
  set_color(_Yellow, BG);
  printf("Day ");
  print_num((unsigned)day, 4);
  printf("  ");
  print_hh((unsigned)hour);
  printf(":00 ");
  printf(daytime ? "day  " : "night");
  printf("   ");
  set_color(_Green, BG);
  printf("grass ");
  print_num((unsigned)st.grass, 4);
  printf("  ");
  set_color(_PureWhite, BG);
  printf("sheep ");
  print_num((unsigned)st.sheep, 4);
  printf("  ");
  set_color(_Red, BG);
  printf("wolves ");
  print_num((unsigned)st.wolf, 4);
  printf("\n");

  set_color(_Sky, BG);
  if (dead)
    printf("All animals dead.");
  else {
    printf("seed ");
    print_u64(seed);
  }
  printf("   [c] exit\n");
}

int main(void) {

  uint64_t seed;
  if (FIXED_SEED)
    seed = (uint64_t)FIXED_SEED;
  else {
    uint64_t t = get_ticks();
    seed = t ^ (uintptr_t)&t;
  }
  rng_seed(seed);
  init_world();
  while (getchar_raw()) {
  }

  set_color(_Yantar, BG);
  cli_clear();
  printf(border);
  printf("\n");

  int day = 1, hour = DAY_FROM;
  while (true) {
    Stats st = stats();
    bool dead = st.sheep == 0 && st.wolf == 0;
    render(day, hour, st, seed, dead);
    if (dead) {
      for (int i = 0; i < 100; i++) {
        delay_ms(30);
        if (getchar_raw())
          break;
      }
      break;
    }
    step(hour);
    if (++hour >= 24) {
      hour = 0;
      day++;
    }
    for (int i = 0; i < TICK_MS / 30; i++) {
      delay_ms(30);
      if (getchar_raw() == 'c') {
        set_color(_Yantar, _TermBG);
        cli_clear();
        return 0;
      }
    }
  }
  set_color(_Yantar, _TermBG);
  cli_clear();
  return 0;
}
