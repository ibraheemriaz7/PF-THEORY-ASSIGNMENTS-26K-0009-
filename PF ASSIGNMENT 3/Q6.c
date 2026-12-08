/* ASSIGNMENT 3 QUESTION 6
 * Name:    Ibraheem Riaz
 * Roll No: 26K-0009
 * Class:   BAI 1A
 *
 * Prints the first N taxicab numbers with two cube-sum pairs each.
 * Usage: question6 N
 */

#include <stdio.h>
#include <stdlib.h>

int compare(const void *x, const void *y)
{
    unsigned long long p = *(const unsigned long long *)x;
    unsigned long long q = *(const unsigned long long *)y;

    if (p < q) return -1;
    if (p > q) return 1;
    return 0;
}

unsigned long long cube(unsigned long long a)
{
    return a * a * a;
}

int main(int argc, char *argv[])
{
    if (argc != 2) {
        printf("Error: usage is %s <N>\n", argv[0]);
        return 1;
    }

    int n = atoi(argv[1]);
    if (n < 1) {
        printf("Error: N must be 1 or greater\n");
        return 1;
    }

    unsigned long long *taxi = (unsigned long long *)malloc(n * sizeof(unsigned long long));
    if (taxi == NULL) {
        printf("Not enough memory\n");
        return 1;
    }

    int limit = 20;
    int found = 0;

    while (found < n) {
        unsigned long long total = (unsigned long long)limit * (limit + 1) / 2;
        unsigned long long *sums = (unsigned long long *)malloc(total * sizeof(unsigned long long));
        if (sums == NULL) {
            printf("Not enough memory\n");
            free(taxi);
            return 1;
        }

        unsigned long long k = 0;
        for (int i = 1; i <= limit; i++) {
            for (int j = i; j <= limit; j++) {
                sums[k] = cube(i) + cube(j);
                k++;
            }
        }
        qsort(sums, total, sizeof(sums[0]), compare);

        /* sums above this may be missing a pair, so they are not trusted yet */
        unsigned long long safe = cube(limit + 1);

        found = 0;
        for (unsigned long long idx = 1; idx < total && found < n; idx++) {
            if (sums[idx] > safe)
                break;
            if (sums[idx] == sums[idx - 1] && (found == 0 || taxi[found - 1] != sums[idx])) {
                taxi[found] = sums[idx];
                found++;
            }
        }

        free(sums);
        if (found < n)
            limit = limit * 2;
    }

    for (int t = 0; t < n; t++) {
        printf("%d. %llu", t + 1, taxi[t]);
        int pairs = 0;
        for (int i = 1; i <= limit; i++) {
            for (int j = i; j <= limit; j++) {
                if (pairs < 2 && cube(i) + cube(j) == taxi[t]) {
                    printf(" = %d^3 + %d^3", i, j);
                    pairs++;
                }
            }
        }
        printf("\n");
    }

    free(taxi);
    return 0;
}
