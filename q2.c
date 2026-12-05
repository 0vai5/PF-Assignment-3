#include <stdio.h>
#include <stdlib.h>

static void release_grid(int **g, int count)
{
    for (int i = 0; i < count; i++)
        free(g[i]);
    free(g);
}

static int **make_grid(int n)
{
    int **g = (int **)malloc(sizeof(int *) * n);
    if (!g)
        return NULL;

    for (int i = 0; i < n; i++) {
        g[i] = (int *)malloc(sizeof(int) * n);
        if (!g[i]) {
            release_grid(g, i);
            return NULL;
        }
    }
    return g;
}

int main(int argc, char **argv)
{
    if (argc < 2 || argc > 2) {
        printf("Usage: provide exactly one input file.\n");
        return 1;
    }

    FILE *fp = fopen(argv[1], "r");
    if (!fp) {
        printf("Could not open the given file.\n");
        return 1;
    }

    int n, rounds;
    fscanf(fp, "%d", &n);
    fscanf(fp, "%d", &rounds);

    int **current = make_grid(n);
    if (!current) {
        printf("Out of memory.\n");
        fclose(fp);
        return 1;
    }

    int **next = make_grid(n);
    if (!next) {
        printf("Out of memory.\n");
        release_grid(current, n);
        fclose(fp);
        return 1;
    }

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fscanf(fp, "%d", &current[i][j]);

    for (int i = 0; i < n; i++)
        for (int j = 0; j < n; j++)
            fscanf(fp, "%d", &next[i][j]);

    int round = 0;
    while (round < rounds) {
        for (int i = 0; i < n; i++) {
            for (int j = 0; j < n; j++) {
                int alive = 0;

                for (int di = -1; di <= 1; di++) {
                    for (int dj = -1; dj <= 1; dj++) {
                        int ni = i + di;
                        int nj = j + dj;

                        if (di == 0 && dj == 0)
                            continue;
                        if (ni < 0 || nj < 0 || ni >= n || nj >= n)
                            continue;
                        if (current[ni][nj] == 1)
                            alive++;
                    }
                }

                if (current[i][j] == 1)
                    next[i][j] = (alive == 2 || alive == 3) ? 1 : 0;
                else
                    next[i][j] = (alive == 3) ? 1 : 0;
            }
        }

        for (int i = 0; i < n; i++)
            for (int j = 0; j < n; j++)
                current[i][j] = next[i][j];

        round++;
    }

    printf("Grid after %d generations:\n", rounds);
    for (int i = 0; i < n; i++) {
        for (int j = 0; j < n; j++)
            printf("%d ", current[i][j]);
        printf("\n");
    }

    release_grid(current, n);
    release_grid(next, n);
    fclose(fp);

    return 0;
}