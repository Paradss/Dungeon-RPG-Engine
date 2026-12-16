#include <stdio.h>
#include <string.h>
#include "memory_tracker.h"
#include "map.h"

#define MAX_LINE 1024

/* Baris komentar = diawali '#' lalu spasi/tab/akhir baris (contoh: "# Level 1").
 * Baris dinding peta seperti "#P.....#" atau "#######" TIDAK dianggap komentar. */
static int is_comment(const char *line)
{
    if (line[0] != '#')
        return 0;
    return (line[1] == ' ' || line[1] == '\t' || line[1] == '\0' ||
            line[1] == '\n' || line[1] == '\r');
}

/* Membuang karakter newline di akhir baris, mengembalikan panjang baru. */
static int strip_newline(char *line)
{
    int len = (int)strlen(line);

    while (len > 0 && (line[len - 1] == '\n' || line[len - 1] == '\r')) {
        line[len - 1] = '\0';
        len--;
    }
    return len;
}

void free_map(char **grid, int total_rows)
{
    int i;

    if (grid == NULL)
        return;
    for (i = 0; i < total_rows; i++) {
        if (grid[i] != NULL)
            FREE(grid[i]);
    }
    FREE(grid);
}

int load_map(const char *filename, char ***grid, int *total_rows, int *total_cols)
{
    FILE *fp;
    char line[MAX_LINE];
    char **g;
    int rows = 0;
    int cols = 0;
    int len;
    int r;
    int i;

    *grid = NULL;
    *total_rows = 0;
    *total_cols = 0;

    fp = fopen(filename, "r");
    if (fp == NULL) {
        printf("Error: cannot open map file '%s'\n", filename);
        return 0;
    }

    /* ---------- PASS 1: hitung baris & lebar maksimum ---------- */
    while (fgets(line, MAX_LINE, fp) != NULL) {
        if (strncmp(line, "===", 3) == 0)
            break;
        if (is_comment(line))
            continue;
        len = strip_newline(line);
        if (len == 0)
            continue;
        rows++;
        if (len > cols)
            cols = len;
    }

    if (rows == 0 || cols == 0) {
        printf("Error: map file '%s' is empty or corrupted\n", filename);
        fclose(fp);
        return 0;
    }

    /* ---------- Alokasi grid ---------- */
    g = (char **)MALLOC(rows * sizeof(char *));
    if (g == NULL) {
        printf("Error: out of memory\n");
        fclose(fp);
        return 0;
    }
    for (i = 0; i < rows; i++)
        g[i] = NULL;

    for (i = 0; i < rows; i++) {
        g[i] = (char *)MALLOC(cols + 1);
        if (g[i] == NULL) {
            printf("Error: out of memory\n");
            free_map(g, rows);
            fclose(fp);
            return 0;
        }
        memset(g[i], ' ', cols);
        g[i][cols] = '\0';
    }

    /* ---------- PASS 2: isi grid ---------- */
    rewind(fp);
    r = 0;
    while (r < rows && fgets(line, MAX_LINE, fp) != NULL) {
        if (strncmp(line, "===", 3) == 0)
            break;
        if (is_comment(line))
            continue;
        len = strip_newline(line);
        if (len == 0)
            continue;
        memcpy(g[r], line, len);
        r++;
    }

    fclose(fp);

    *grid = g;
    *total_rows = rows;
    *total_cols = cols;
    return 1;
}
