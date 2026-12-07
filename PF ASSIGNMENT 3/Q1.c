/*ASSIGNMENT 3 QUESTION 1
 * Name:    Ibraheem Riaz
 * Roll No: 26K-0009
 * Class:   BAI 1A
 
 * Question 1: Conway's Game of Life
 * Reads the grid size, number of generations and the starting grid from a
 * file given as a command-line argument, stores the grids with malloc
 *
 * USING: Q1 INPUT.TXT
 */

#include <stdio.h>
#include <stdlib.h>

//Count live neighbors of cell (r, c). Cells outside the grid count as dead.
int countNeighbors(int **grid, int n, int r, int c)
{
    int count = 0;
    int i, j;

    for (i = r - 1; i <= r + 1; i++)
    {
        for (j = c - 1; j <= c + 1; j++)
        {
            if (i == r && j == c)
                continue;                       /* skip the cell itself */
            if (i >= 0 && i < n && j >= 0 && j < n)
                count += grid[i][j];
        }
    }
    return count;
}

void printGrid(int **grid, int n)
{
    int i, j;
    for (i = 0; i < n; i++)
    {
        for (j = 0; j < n; j++)
            printf("%d ", grid[i][j]);
        printf("\n");
    }
}

int main(int argc, char *argv[])
{
    int n, gens, i, j, g;
    int **curr_grid, **next_grid, **temp;
    FILE *fp;

    /*Command-line aurguments validation */
    if (argc != 2)
    {
        printf("Error: usage is\n%s <filename>\n", argv[0]);
        return 1;
    }

    fp = fopen(argv[1], "r");
    if (fp == NULL)
    {
        printf("Error: could not open file %s\n", argv[1]);
        return 1;
    }

    fscanf(fp, "%d", &n);       /* Reading Line 1(grid size)*/
    fscanf(fp, "%d", &gens);    /* Reading Line 2(generations)*/

    /* Declaration of both grids */
    curr_grid = (int **)malloc(n * sizeof(int *));
    next_grid = (int **)malloc(n * sizeof(int *));
    if (curr_grid == NULL || next_grid == NULL)
    {
        printf("Error: memory allocation failed\n");
        fclose(fp);
        return 1;
    }
    for (i = 0; i < n; i++)
    {
        curr_grid[i] = (int *)malloc(n * sizeof(int));
        next_grid[i] = (int *)malloc(n * sizeof(int));
        if (curr_grid[i] == NULL || next_grid[i] == NULL)
        {
            printf("Error: memory allocation failed\n");
            fclose(fp);
            return 1;
        }
    }

    /* Read the initial grid */
    for (i = 0; i < n; i++)
        for (j = 0; j < n; j++)
            fscanf(fp, "%d", &curr_grid[i][j]);
    fclose(fp);

    printf("Generation 0:\n");
    printGrid(curr_grid, n);

    /* Simulation */
    for (g = 1; g <= gens; g++)
    {
        for (i = 0; i < n; i++)
        {
            for (j = 0; j < n; j++)
            {
                int neighbors = countNeighbors(curr_grid, n, i, j);

                if (curr_grid[i][j] == 1)
                {
                    if (neighbors < 2 || neighbors > 3)
                        next_grid[i][j] = 0;    /* under/overpopulation */
                    else
                        next_grid[i][j] = 1;    /* survives */
                }
                else
                {
                    if (neighbors == 3)
                        next_grid[i][j] = 1;    /* reproduction */
                    else
                        next_grid[i][j] = 0;
                }
            }
        }

        /* Swapping the grids*/
        temp = curr_grid;
        curr_grid = next_grid;
        next_grid = temp;

        printf("\nGeneration %d:\n", g);
        printGrid(curr_grid, n);
    }

    /* FREE */
    for (i = 0; i < n; i++)
    {
        free(curr_grid[i]);
        free(next_grid[i]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}