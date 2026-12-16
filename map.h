#ifndef MAP_H
#define MAP_H

/* Membaca file .map dan mengalokasikan grid 2D secara dinamis.
 * Return 1 jika sukses, 0 jika gagal (file hilang / rusak / memori habis).
 * Hasil dikembalikan lewat pointer: grid, total_rows, total_cols. */
int load_map(const char *filename, char ***grid, int *total_rows, int *total_cols);

/* Membebaskan seluruh memori grid (setiap baris, lalu array pointer-nya). */
void free_map(char **grid, int total_rows);

#endif
