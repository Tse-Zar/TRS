#include <stdio.h>
#include <stdbool.h>
#include <colors.h>
#include <stdlib.h>

#define HEIGH 20
#define WIDTH 20

#define FIRST_INIT 40
// neeed functions to draw wolf, sheep and plant in framebuf

void lyfe(void) {

}

int main() {
    set_color(_Blue, _DarkerCrust);
    cli_clear();

    uint64_t in = get_ticks();

    pcg32_srandom(in, (uintptr_t)&in);

    uint32_t f_x = pcg32_boundedrand(WIDTH);
    uint32_t f_y = pcg32_boundedrand(HEIGH);

    for(int i = 0; i <= HEIGH; ++i) {
        for(int j = 0; j <= WIDTH; ++j) {
            if(j == 0 || j == WIDTH || i == 0 || i == HEIGH)
                printf("#");
            else
                printf(".");
        }

        printf("\n");
    }

    for(int i = 0; i < FIRST_INIT; ++i) {
        set_crsr(f_x, f_y);
        printf("*");

        f_x = pcg32_boundedrand(WIDTH - 2) + 1;
        f_y = pcg32_boundedrand(HEIGH - 2) + 1;
    }
    while(false) {
        lyfe();
    }
    set_crsr(0, HEIGH + 1);
    return 0;
}
