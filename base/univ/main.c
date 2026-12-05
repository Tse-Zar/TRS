#include <stdio.h>
#include <stdbool.h>
#include <colors.h>
#include <stdlib.h>

#define HEIGH 20
#define WIDTH 20
// neeed functions to draw wolf, sheep and plant in framebuf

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

    set_crsr(f_x, f_y);
    printf("*");
    return 0;
}
