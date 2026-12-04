#define _POSIX_C_SOURCE 199309L
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <time.h>
#include <signal.h>

#define WIDTH  45
#define HEIGHT 22

#define INIT_SHEEP  28
#define INIT_WOLVES 7
#define INIT_GRASS  (WIDTH * HEIGHT - INIT_SHEEP - INIT_WOLVES)

#define SHEEP_START_ENERGY 15
#define WOLF_START_ENERGY 25
#define GRASS_ENERGY 6
#define SHEEP_ENERGY_VALUE 14
#define SHEEP_REPRODUCE_ENERGY 28
#define WOLF_REPRODUCE_ENERGY 45

typedef enum {
    EMPTY,
    GRASS,
    SHEEP,
    WOLF
} EntityType;

typedef struct {
    EntityType type;
    int energy;
    bool moved;
} Cell;

Cell grid[HEIGHT][WIDTH];
volatile sig_atomic_t running = 1;

void handle_sigint(int sig) {
    (void)sig;
    running = 0;
}

void sleep_ms(int milliseconds) {
    struct timespec ts;
    ts.tv_sec = milliseconds / 1000;
    ts.tv_nsec = (milliseconds % 1000) * 1000000L;
    nanosleep(&ts, NULL);
}

void spawn_entities(EntityType type, int count, int energy) {
    int placed = 0;
    while (placed < count) {
        int x = rand() % WIDTH;
        int y = rand() % HEIGHT;
        if (grid[y][x].type == EMPTY) {
            grid[y][x].type = type;
            grid[y][x].energy = energy;
            placed++;
        }
    }
}

void init_grid(void) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].type = EMPTY;
            grid[y][x].energy = 0;
            grid[y][x].moved = false;
        }
    }

    spawn_entities(GRASS, INIT_GRASS, 0);
    spawn_entities(SHEEP, INIT_SHEEP, SHEEP_START_ENERGY);
    spawn_entities(WOLF, INIT_WOLVES, WOLF_START_ENERGY);
}

void update_simulation(int hour) {
    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            grid[y][x].moved = false;
        }
    }

    int grass_spawns = (hour >= 6 && hour <= 20) ? 7 : 1;
    for (int i = 0; i < grass_spawns; i++) {
        int gx = rand() % WIDTH;
        int gy = rand() % HEIGHT;
        if (grid[gy][gx].type == EMPTY) {
            grid[gy][gx].type = GRASS;
        }
    }

    int dx[] = {-1, 0, 1, -1, 1, -1, 0, 1};
    int dy[] = {-1, -1, -1, 0, 0, 1, 1, 1};

    for (int y = 0; y < HEIGHT; y++) {
        for (int x = 0; x < WIDTH; x++) {
            Cell *curr = &grid[y][x];
            if (curr->type == EMPTY || curr->type == GRASS || curr->moved) continue;

            curr->moved = true;
            curr->energy--;

            if (curr->energy <= 0) {
                curr->type = EMPTY;
                continue;
            }

            EntityType target = (curr->type == WOLF) ? SHEEP : GRASS;
            int target_x = -1, target_y = -1;
            int empty_x = -1, empty_y = -1;

            int dirs[8] = {0, 1, 2, 3, 4, 5, 6, 7};
            for (int i = 7; i > 0; i--) {
                int j = rand() % (i + 1);
                int temp = dirs[i];
                dirs[i] = dirs[j];
                dirs[j] = temp;
            }

            for (int i = 0; i < 8; i++) {
                int nx = x + dx[dirs[i]];
                int ny = y + dy[dirs[i]];
                if (nx >= 0 && nx < WIDTH && ny >= 0 && ny < HEIGHT) {
                    if (grid[ny][nx].type == target && target_x == -1) {
                        target_x = nx;
                        target_y = ny;
                    } else if (grid[ny][nx].type == EMPTY && empty_x == -1) {
                        empty_x = nx;
                        empty_y = ny;
                    }
                }
            }

            int move_x = -1, move_y = -1;
            if (target_x != -1) {
                move_x = target_x;
                move_y = target_y;
                curr->energy += (curr->type == WOLF) ? SHEEP_ENERGY_VALUE : GRASS_ENERGY;
            } else if (empty_x != -1) {
                move_x = empty_x;
                move_y = empty_y;
            }

            if (move_x != -1) {
                int repro_threshold = (curr->type == WOLF) ? WOLF_REPRODUCE_ENERGY : SHEEP_REPRODUCE_ENERGY;

                if (curr->energy >= repro_threshold) {
                    curr->energy /= 2;
                    grid[move_y][move_x] = *curr;
                } else {
                    grid[move_y][move_x] = *curr;
                    curr->type = EMPTY;
                    curr->energy = 0;
                }
            }
        }
    }
}

void render(int day, int hour) {
    int grass_cnt = 0, sheep_cnt = 0, wolf_cnt = 0;

    printf("\033[H");

    printf("+");
    for (int x = 0; x < WIDTH; x++) printf("-");
    printf("+\n");

    for (int y = 0; y < HEIGHT; y++) {
        printf("|");
        for (int x = 0; x < WIDTH; x++) {
            switch (grid[y][x].type) {
                case EMPTY:
                    printf(" ");
                    break;
                case GRASS:
                    printf("\033[32m.\033[0m");
                    grass_cnt++;
                    break;
                case SHEEP:
                    printf("\033[97mO\033[0m");
                    sheep_cnt++;
                    break;
                case WOLF:
                    printf("\033[91mW\033[0m");
                    wolf_cnt++;
                    break;
            }
        }
        printf("|\n");
    }

    printf("+");
    for (int x = 0; x < WIDTH; x++) printf("-");
    printf("+\n");

    const char *time_of_day = (hour >= 6 && hour < 18) ? "День ☀ " : "Ночь ☾ ";
    printf("День: %-4d | Время: %02d:00 (%s)\n", day, hour, time_of_day);
    printf("\033[32mТрава (.): %-4d\033[0m | \033[97mОвцы (O): %-4d\033[0m | \033[91mВолки (W): %-4d\033[0m\n",
           grass_cnt, sheep_cnt, wolf_cnt);
    printf("Нажмите Ctrl+C для выхода\n");
    fflush(stdout);
}

int main(void) {
    srand((unsigned int)time(NULL));
    signal(SIGINT, handle_sigint);

    // Очистка экрана и скрытие курсора
    printf("\033[2J\033[?25l");

    init_grid();

    int day = 1;
    int hour = 6;

    while (running) {
        render(day, hour);
        update_simulation(hour);

        hour++;
        if (hour >= 24) {
            hour = 0;
            day++;
        }

        sleep_ms(300);
    }

    printf("\033[?25h\nСимуляция завершена.\n");
    return 0;
}
