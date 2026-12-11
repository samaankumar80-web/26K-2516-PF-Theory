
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
    int rows = 3 * m + 1;
    int cols = 4 * m + 1;

    // Step 1: fill the whole grid with spaces
    for (int r = 0; r < rows; r++)
        for (int c = 0; c < cols; c++)
            grid[r][c] = ' ';

    //Step 2: place the stars of each side (left and right together) 
    for (int i = 0; i <= m; i++) {
        grid[i][2 * m - i] = '*';             
        grid[i][2 * m + i] = '*';             
        grid[m][i] = '*';                     
        grid[m][4 * m - i] = '*';             
        grid[m + i][i] = '*';                
        grid[m + i][4 * m - i] = '*';         
        grid[2 * m + i][m - i] = '*';         
        grid[2 * m + i][3 * m + i] = '*';     
        grid[3 * m - i][2 * i] = '*';         
        grid[3 * m - i][4 * m - 2 * i] = '*'; 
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
