#include <stdio.h>
#include <stdbool.h>
#include <colors.h>

#define HEIGH 20
#define WIDTH 20
// neeed functions to draw wolf, sheep and plant in framebuf

int main() {
    set_color(_Blue, _DarkerCrust);
    cli_clear();

    for(int i = 0; i <= HEIGH; ++i) {
        for(int j = 0; j <= WIDTH; ++j) {
            if(j == 0 || j == WIDTH || i == 0 || i == HEIGH)
                printf("#");
            else
                printf(".");
        }

        printf("\n");
    }
    return 0;
}
