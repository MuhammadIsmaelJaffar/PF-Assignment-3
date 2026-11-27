#include <stdio.h>
#include <stdlib.h>


int count_neighbors(int **grid,int n, int r,int c)
{
    int live = 0;
    for (int i = r - 1; i <= r + 1; i++)
    {
        for (int j = c - 1; j <= c + 1; j++)
        {
            if (i == r && j == c)
            {
                continue;
            }
            if (i >= 0 && i < n && j >= 0 && j < n)
            {
                if (grid[i][j] == 1)
                {
                    live++;
                }
            }
        }
    }
    return live;
}



int main(int argc,char *argv[])
{
    if (argc != 2)
    {
        printf("Please provide input filename\n");
        return 1;
    }

    FILE *fp = fopen(argv[1],"r");
    if (fp == NULL)
    {
        printf("Could not open file\n");
        return 1;
    }

    int n,gen;
    fscanf(fp,"%d %d", &n,&gen);

    int **curr_grid = malloc(n * sizeof(int *));
    int **next_grid = malloc(n * sizeof(int *));

    if (curr_grid == NULL || next_grid == NULL)
    {
        printf("Memory allocation failed\n");
        fclose(fp);
        return 1;
    }

    for (int i = 0; i < n; i++)
    {
        curr_grid[i] = malloc(n * sizeof(int));
        next_grid[i] = malloc(n * sizeof(int));
    }

    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < n; j++)
        {
            fscanf(fp, "%d",&curr_grid[i][j]);
        }
    }
    fclose(fp);

    for (int g = 1; g <= gen; g++)
    {
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                int neighbors = count_neighbors(curr_grid, n,i, j);
                if (curr_grid[i][j] == 1)
                {
                    if (neighbors < 2 || neighbors > 3)
                    {
                        next_grid[i][j] = 0;
                    }
                    else
                    {
                        next_grid[i][j] = 1;
                    }
                }
                else
                {
                    if (neighbors == 3)
                    {
                        next_grid[i][j] = 1;
                    }
                    else
                    {
                        next_grid[i][j] = 0;
                    }
                }
            }
        }

        printf("Generation %d:\n",g);
        for (int i = 0; i < n; i++)
        {
            for (int j = 0; j < n; j++)
            {
                curr_grid[i][j] = next_grid[i][j];
                printf("%d ",curr_grid[i][j]);
            }
            printf("\n");
        }
        printf("\n");
    }

    for (int i = 0; i < n; i++)
    {
        free(curr_grid[i]);
        free(next_grid[i]);
    }
    free(curr_grid);
    free(next_grid);

    return 0;
}