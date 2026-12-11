
#include <stdio.h>

#define MAX 200

int main() {
    char grid[MAX][MAX];
    int n;

    // Ask the user for N and check it is odd and fits in the grid 
    printf("Enter the value of N (odd, 3 to 49): ");
    scanf("%d", &n);
    if (n < 3 || n % 2 == 0 || n > 49) {
        printf("Invalid N.\n");
        return 1;
    }

    int m = n - 1;
    int rows = 2 * m + 1;
    int cols = 4 * m + 1;

    // Step 1: fill the whole grid with spaces 
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            grid[r][c] = ' ';

    // Step 2: place the stars of each side 
    for (int i = 0; i <= m; i++) {
        grid[i][2 * m - 2 * i] = '*';     // upper-left side  
        grid[i][2 * m + 2 * i] = '*';     // upper-right side 
        grid[m + i][i] = '*';             // lower-left side  
        grid[m + i][4 * m - i] = '*';     // lower-right side 
        grid[2 * m][m + 2 * i] = '*';     // bottom side      
    }

    // Step 3: print the grid row by row 
    for (int r = 0; r < rows; r++) {
        for (int c = 0; c < cols; c++) {
            putchar(grid[r][c]);
        }
        putchar('\n');
    }
    return 0;
}
