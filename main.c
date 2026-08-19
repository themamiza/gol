#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <unistd.h>

/* World size */
#define WIDTH 128
#define HEIGHT 32
/* Characters */
#define BORDER ' '
#define LIVE_CELL '*'
#define DEAD_CELL ' '

/* Delay between ticks in useconds */
#define UDELAY 100000

/* Store the current state and calculate the new state. */
int world[HEIGHT][WIDTH];
int nworld[HEIGHT][WIDTH];

/* Clear the screen using a escape sequence. */
void clear_screen() {
    printf("\033[H\033[2J");
}

/* Use srand() to generate a (pseudo) random world. */
void init_world() {
    srand((unsigned)(time(NULL)));
    for (int i = 0; i < HEIGHT; ++i)
        for (int j = 0; j < WIDTH; ++j)
            world[i][j] = rand() % 2;
}

void draw() {
    for (size_t i = 0; i < HEIGHT; ++i) {
        for (size_t j = 0; j < WIDTH; ++j) {
            /* Print the border and the inside world.
               TODO: Could get rid of the border. */
            if (i == 0 || j == 0 || i == HEIGHT-1 || j == WIDTH-1)
                printf("%c", BORDER);
            else
                printf("%c", world[i][j] ? LIVE_CELL : DEAD_CELL);
        }
        printf("\n");
    }
}

int count_neighbors(int y, int x) {
    /* Since the cells are stored in binary,
       we can just sum the neighboring cells. */
    return world[y-1][x]
         + world[y+1][x]
         + world[y][x-1]
         + world[y][x+1]
         + world[y-1][x-1]
         + world[y+1][x+1]
         + world[y+1][x-1]
         + world[y-1][x+1];
}

void next_evolution() {
    /* Start from 1 to avoid evolving the borders. */
    for (size_t i = 1; i < HEIGHT-1; ++i) {
        for (size_t j = 1; j < WIDTH-1; j++) {
            short unsigned int n = count_neighbors(i, j);

            if (world[i][j]) {
                /* Live cells */
                /* Underpopulation or Overpopulation  */
                nworld[i][j] = n < 2 || n > 3 ? 1 : 0;
                /* Survival */
                nworld[i][j] = n == 2 || n == 3 ? 1 : 0;
            }
            /* Reproduction */
            else nworld[i][j] = n == 3 ? 1 : 0;
        }
    }

    for (size_t i = 0; i < HEIGHT; ++i)
            for (size_t j = 0; j < WIDTH; ++j)
                world[i][j] = nworld[i][j];
}

int main() {
    clear_screen();
    init_world();

    while (1) {
        clear_screen();
        next_evolution();
        draw();
        usleep(UDELAY);
    }

    return 0;
}
