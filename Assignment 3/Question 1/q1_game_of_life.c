
#include <stdio.h>
#include <stdlib.h>

// Allocate an n x n grid using a pointer to pointers 
int **createGrid(int n) {
    int **grid = (int **)malloc(n * sizeof(int *));
    for (int i = 0; i < n; i++) {
        grid[i] = (int *)malloc(n * sizeof(int));
    }
    return grid;
}

 //Free an n x n grid 
void freeGrid(int **grid, int n) {
    for (int i = 0; i < n; i++) {
        free(grid[i]);
    }
    free(grid);
}

//Count live neighbours of cell (r, c); cells outside the grid are dead 
int countNeighbours(int **grid, int n, int r, int c) {
    int count = 0;
    for (int i = r - 1; i <= r + 1; i++) {
        for (int j = c - 1; j <= c + 1; j++) {
            if (i == r && j == c) continue;           /* skip the cell itself */
            if (i >= 0 && i < n && j >= 0 && j < n) {//stay inside the grid 
                count += grid[i][j];
            }
        }
    }
    return count;
}

//Print the grid (* = alive, . = dead)
void printGrid(int **grid, int n) {
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            printf("%c ", grid[i][j] ? '*' : '.');
        }
        printf("\n");
    }
    printf("\n");
}

int main(int argc, char *argv[]) {
    //Command-line validation 
    if (argc != 2) {
        printf("Error: please provide the input filename.\nUsage: %s <input file>\n", argv[0]);
        return 1;
    }

    //Open the file and read N and G 
    FILE *fp = fopen(argv[1], "r");
    if (fp == NULL) {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }
    int n, g;
    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &g);

    // Allocate the two grids and read the starting grid 
    int **curr_grid = createGrid(n);
    int **next_grid = createGrid(n);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++) {
            fscanf(fp, "%d", &curr_grid[i][j]);
        }
    }
    fclose(fp);

    printf("Generation 0:\n");
    printGrid(curr_grid, n);

    //Simulate G generations 
    for (int gen = 1; gen <= g; gen++) {
        //Build the next generation from the current one 
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int neighbours = countNeighbours(curr_grid, n, i, j);
                if (curr_grid[i][j] == 1) {
                    //live cell: survives with 2 or 3 neighbours, else dies
                    next_grid[i][j] = (neighbours == 2 || neighbours == 3) ? 1 : 0;
                } else {
                    //dead cell: becomes alive with exactly 3 neighbours 
                    next_grid[i][j] = (neighbours == 3) ? 1 : 0;
                }
            }
        }
        //Swap so the new generation becomes the current one 
        int **temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printf("Generation %d:\n", gen);
        printGrid(curr_grid, n);
    }

    //Free all memory 
    freeGrid(curr_grid, n);
    freeGrid(next_grid, n);
    return 0;
}


