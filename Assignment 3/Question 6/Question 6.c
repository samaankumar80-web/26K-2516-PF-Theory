
#include <stdio.h>
#include <stdlib.h>

int main(int argc, char *argv[]) {
    /* Validate command-line input */
    if (argc != 2) {
        printf("Usage: %s N\n", argv[0]);
        return 1;
    }
    int n = atoi(argv[1]);
    if (n < 1) {
        printf("N must be at least 1.\n");
        return 1;
    }

    int found = 0;
    unsigned long long T = 1;

    while (found < n) {
        int ways = 0;                        // how many (a,b) pairs give T 
        unsigned long long pa[2], pb[2];     // first two pairs found 

        // Try every pair a <= b whose cube sum does not pass T
        for (unsigned long long a = 1; a * a * a * 2 <= T; a++) {
            for (unsigned long long b = a; a * a * a + b * b * b <= T; b++) {
                if (a * a * a + b * b * b == T) {
                    if (ways < 2) {
                        pa[ways] = a;
                        pb[ways] = b;
                    }
                    ways++;
                }
            }
        }

        // Two or more ways -> it is a taxicab number 
        if (ways >= 2) {
            found++;
            printf("%d. %llu = %llu^3 + %llu^3 = %llu^3 + %llu^3\n",
                   found, T, pa[0], pb[0], pa[1], pb[1]);
        }
        T++;   // move on to the next candidate 
    }
    return 0;
}
