#include <stdio.h>
#include <time.h>

#define width 30
#define height 15
#define speed 30

unsigned char map[height][width];
unsigned char nextMap[height][width];

struct timespec ts;

typedef enum{
    dead,
    alive
} state;

void initMap()
{
    for(int row = 0; row < height; row++)
    {
        for(int col = 0; col < width; col++)
        {
            map[row][col] = dead;
        }
        printf("\n");
    }
}

void printMap()
{
    for(int row = 0; row < height; row++)
    {
        for(int col = 0; col < width; col++)
        {
            printf("%c", map[row][col] ? '#' : '.');
        }
        printf("\n");
    }
}

void nextGeneration()
{
    for(int row = 0; row < height; row++)
    {
        for(int col = 0; col < width; col++)
        {
            int neighbors = 0;

            // checking for surrounding 8 neighbors
            for(int dr = -1; dr <= 1; dr++)
            {
                for(int dc = -1; dc <= 1; dc++)
                {
                    if(dr == 0 && dc == 0) continue;
                    // skip over current cell (don't count as a neighbor)

                    // allow wrapping (toroidal world)
                    int r = (row + dr + height) % height;
                    int c = (col + dc + width) % width;

                    neighbors += map[r][c];
                }
            }

            if(map[row][col] == alive)
            {
                if(neighbors < 2 || neighbors > 3)
                {
                    nextMap[row][col] = dead;
                } else nextMap[row][col] = alive;
            } else{
                if(neighbors == 3)
                {
                    nextMap[row][col] = alive;
                } else nextMap[row][col] = dead;
            }
        }
    }

    // update the current map to next buffered map
    for(int row = 0; row < height; row++)
    {
        for(int col = 0; col < width; col++)
        {
            map[row][col] = nextMap[row][col];
        }
    }
}

int main(void)
{
    printf("\033[2J"); // clear screen
    ts.tv_sec = 0;
    ts.tv_nsec = speed * 1000000; // ms

    initMap();

    // glider 1 
    map[1][1] = alive;
    map[2][2] = alive;
    map[3][0] = alive;
    map[3][1] = alive;
    map[3][2] = alive;

    // glider 2
    map[5][10] = alive;
    map[6][11] = alive;
    map[7][9] = alive;
    map[7][10] = alive;
    map[7][11] = alive;

    // glider 3
    map[10][20] = alive;
    map[11][21] = alive;
    map[12][19] = alive;
    map[12][20] = alive;
    map[12][21] = alive;

    /*
    // enter random cells to create different results
    map[4][3] = alive;
    map[7][2] = alive;
    map[1][8] = alive;
    map[4][5] = alive;
    */

    while(1)
    {
        printf("\033[H"); // force cursor top left to prevent overflow
                                 // with ansi escape code
        printMap();
        nextGeneration();
        nanosleep(&ts, NULL);
    }

}