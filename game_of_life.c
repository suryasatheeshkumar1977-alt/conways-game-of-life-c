#include <stdio.h>
#include <stdlib.h>

/* Store the size and cells of the game board. */
typedef struct {
    int rows;
    int cols;
    int **cell;
} Grid;

/* Allocate a dynamic two-dimensional grid and fill it with zeroes. */
int createGrid(Grid *g, int rows, int cols) {
    int i, j;

    g->rows = rows;
    g->cols = cols;
    g->cell = (int **)malloc(rows * sizeof(int *));

    if (g->cell == NULL) {
        return 0;
    }

    for (i = 0; i < rows; i++) {
        g->cell[i] = (int *)malloc(cols * sizeof(int));
        if (g->cell[i] == NULL) {
            for (j = 0; j < i; j++) {
                free(g->cell[j]);
            }
            free(g->cell);
            g->cell = NULL;
            return 0;
        }

        for (j = 0; j < cols; j++) {
            g->cell[i][j] = 0;
        }
    }
    return 1;
}

/* Release all memory used by a grid. */
void freeGrid(Grid *g) {
    int i;
    if (g->cell != NULL) {
        for (i = 0; i < g->rows; i++) {
            free(g->cell[i]);
        }
        free(g->cell);
        g->cell = NULL;
    }
}

/* Read grid dimensions and cell values from a text file. */
int loadGrid(Grid *g, const char *fileName) {
    FILE *fp;
    int i, j, value;

    fp = fopen(fileName, "r");
    if (fp == NULL) {
        printf("Error: Could not open %s\n", fileName);
        return 0;
    }

    if (fscanf(fp, "%d %d", &g->rows, &g->cols) != 2 ||
        g->rows <= 0 || g->cols <= 0 || g->rows > 100 || g->cols > 100) {
        printf("Error: Invalid grid dimensions in the file.\n");
        fclose(fp);
        return 0;
    }

    /* Dimensions were read above; createGrid allocates the cell memory. */
    if (!createGrid(g, g->rows, g->cols)) {
        printf("Error: Not enough memory to create the grid.\n");
        fclose(fp);
        return 0;
    }

    for (i = 0; i < g->rows; i++) {
        for (j = 0; j < g->cols; j++) {
            if (fscanf(fp, "%d", &value) != 1 || (value != 0 && value != 1)) {
                printf("Error: The grid must contain only 0 and 1 values.\n");
                fclose(fp);
                freeGrid(g);
                return 0;
            }
            g->cell[i][j] = value;
        }
    }

    fclose(fp);
    return 1;
}

/* Count the live neighbours around one cell. Cells outside the board are dead. */
int countNeighbours(const Grid *g, int row, int col) {
    int r, c, count = 0;

    for (r = row - 1; r <= row + 1; r++) {
        for (c = col - 1; c <= col + 1; c++) {
            if (r >= 0 && r < g->rows && c >= 0 && c < g->cols) {
                if (!(r == row && c == col)) {
                    count += g->cell[r][c];
                }
            }
        }
    }
    return count;
}

/* Calculate one complete new generation in the separate next grid. */
void nextGeneration(const Grid *current, Grid *next) {
    int i, j, neighbours;

    for (i = 0; i < current->rows; i++) {
        for (j = 0; j < current->cols; j++) {
            neighbours = countNeighbours(current, i, j);

            if (current->cell[i][j] == 1) {
                if (neighbours == 2 || neighbours == 3) {
                    next->cell[i][j] = 1; /* The cell survives. */
                } else {
                    next->cell[i][j] = 0; /* The cell dies. */
                }
            } else {
                if (neighbours == 3) {
                    next->cell[i][j] = 1; /* A new cell is born. */
                } else {
                    next->cell[i][j] = 0; /* The cell stays dead. */
                }
            }
        }
    }
}

/* Display live cells as O and dead cells as . */
void displayGrid(const Grid *g, int generation) {
    int i, j;

    printf("\nGeneration %d\n", generation);
    for (i = 0; i < g->rows; i++) {
        for (j = 0; j < g->cols; j++) {
            if (g->cell[i][j] == 1) {
                printf("O ");
            } else {
                printf(". ");
            }
        }
        printf("\n");
    }
}

int main(void) {
    Grid current, next;
    int generations, step;
    int **temporary;

    current.cell = NULL;
    next.cell = NULL;

    printf("CONWAY'S GAME OF LIFE\n");
    if (!loadGrid(&current, "seed.txt")) {
        return 1;
    }

    if (!createGrid(&next, current.rows, current.cols)) {
        printf("Error: Not enough memory for the second grid.\n");
        freeGrid(&current);
        return 1;
    }

    printf("Enter number of generations: ");
    if (scanf("%d", &generations) != 1 || generations < 0) {
        printf("Please enter a non-negative whole number.\n");
        freeGrid(&current);
        freeGrid(&next);
        return 1;
    }

    printf("\nLegend: O = alive, . = dead\n");
    displayGrid(&current, 0);

    for (step = 1; step <= generations; step++) {
        nextGeneration(&current, &next);

        /* Swap the cell pointers: next becomes current for the next round. */
        temporary = current.cell;
        current.cell = next.cell;
        next.cell = temporary;

        displayGrid(&current, step);
    }

    freeGrid(&current);
    freeGrid(&next);
    return 0;
}
