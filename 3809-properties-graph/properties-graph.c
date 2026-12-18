
#include <stdlib.h>
#include <stdbool.h>

int parent[100];

int find(int x)
{
    if (parent[x] != x)
        parent[x] = find(parent[x]);

    return parent[x];
}

void unite(int a, int b)
{
    int pa = find(a);
    int pb = find(b);

    if (pa != pb)
        parent[pa] = pb;
}

int numberOfComponents(int** properties, int n,
                       int* propertiesColSize, int k)
{
    int m = propertiesColSize[0];

    bool present[100][101] = {false};

    // Initialize parent array
    for (int i = 0; i < n; i++)
        parent[i] = i;

    // Remove duplicate values using boolean array
    for (int i = 0; i < n; i++)
    {
        for (int j = 0; j < m; j++)
        {
            present[i][properties[i][j]] = true;
        }
    }

    // Compare every pair of rows
    for (int i = 0; i < n; i++)
    {
        for (int j = i + 1; j < n; j++)
        {
            int count = 0;

            for (int x = 1; x <= 100; x++)
            {
                if (present[i][x] && present[j][x])
                    count++;
            }

            if (count >= k)
                unite(i, j);
        }
    }

    // Count connected components
    int components = 0;

    for (int i = 0; i < n; i++)
    {
        if (find(i) == i)
            components++;
    }

    return components;
}
