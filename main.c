#include <stdio.h>
#include <string.h>
#include "memory_tracker.h"
#include "map.h"
#include "engine.h"
#include "combat.h"
#include "inventory.h"

/* =========================================================================
   BAGIAN PEMILIK MODUL MAP (Helper untuk mencari posisi 'P' & render grid)
   ========================================================================= */
static void find_player_start(char **grid, int rows, int cols, int *px, int *py) {
    int r, c;
    *px = 1;
    *py = 1;
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            if (grid[r][c] == 'P') {
                *px = c;
                *py = r;
                grid[r][c] = '.';
                return;
            }
        }
    }
}

static void render_map(char **grid, int rows, int cols, int px, int py) {
    int r, c;
    printf("\n=== Dungeon Map ===\n");
    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            if (r == py && c == px) {
                putchar('P');
            } else {
                putchar(grid[r][c]);
            }
        }
        putchar('\n');
    }
}

/* =========================================================================
   BAGIAN MAIN / KOORDINATOR UTAMA (Menyatukan Map, Engine, Combat, Inventory)
   ========================================================================= */
int main(void) {
    char **grid = NULL;
    int total_rows = 0;
    int total_cols = 0;
    int player_x = 1;
    int player_y = 1;
    int running = 1;
    char cmd;

    Fighter player;
    Inventory inv;

    /* --- 1. INISIALISASI MODUL MAP --- */
    if (!load_map("tutorial.map", &grid, &total_rows, &total_cols)) {
        return 1;
    }
    find_player_start(grid, total_rows, total_cols, &player_x, &player_y);

    /* --- 2. INISIALISASI MODUL COMBAT & PLAYER --- */
    combat_init();
    init_player(&player, "Adventurer");

    /* --- 3. INISIALISASI MODUL INVENTORY --- */
    inventory_init(&inv);

    /* --- LOOP UTAMA GAME --- */
    while (running && player.hp > 0) {
        int move_status;
        char current_tile;

        render_map(grid, total_rows, total_cols, player_x, player_y);
        printf("HP: %d/%d | ATK: %d | DEF: %d | Combat Potions: %d | Bag: %d/%d\n",
               player.hp, player.max_hp, player.attack, player.defense,
               player.potions, inv.count, INVENTORY_CAPACITY);
        printf("Move (w/a/s/d), Inventory (i), Use Bag Item (u), Quit (q): ");

        if (scanf(" %c", &cmd) != 1) {
            break;
        }
        {
            int ch;
            while ((ch = getchar()) != '\n' && ch != EOF) {}
        }

        if (cmd == 'q' || cmd == 'Q') {
            running = 0;
            continue;
        }

        /* --- AKSES MODUL INVENTORY --- */
        if (cmd == 'i' || cmd == 'I') {
            inventory_print(&inv);
            continue;
        }

        if (cmd == 'u' || cmd == 'U') {
            int slot;
            if (inv.count == 0) {
                printf("Inventory is empty!\n");
                continue;
            }
            inventory_print(&inv);
            printf("Choose slot to use (1-%d): ", INVENTORY_CAPACITY);
            if (scanf("%d", &slot) == 1) {
                int ch;
                while ((ch = getchar()) != '\n' && ch != EOF) {}
                if (inventory_use_item(&inv, slot - 1, &player.hp, player.max_hp,
                                       &player.attack, &player.defense)) {
                    printf("Item used!\n");
                } else {
                    printf("Invalid slot!\n");
                }
            }
            continue;
        }

        /* --- AKSES MODUL ENGINE (Pergerakan & Cek Tile) --- */
        move_status = process_movement(grid, total_rows, total_cols, &player_x, &player_y, cmd);

        if (move_status == 0) {
            printf("Blocked!\n");
            continue;
        }

        current_tile = grid[player_y][player_x];

        /* --- EVENT TILE 'M' (Magic Potion masuk ke Inventory) --- */
        if (current_tile == 'M') {
            Item potion;
            potion.type = ITEM_POTION;
            strcpy(potion.name, "Magic Potion");
            potion.value = 30;

            if (inventory_is_full(&inv)) {
                int slot;
                inventory_print(&inv);
                printf("Bag full! Replace slot (1-%d) or 0 to leave it: ", INVENTORY_CAPACITY);
                if (scanf("%d", &slot) == 1) {
                    int ch;
                    while ((ch = getchar()) != '\n' && ch != EOF) {}
                    if (slot >= 1 && slot <= INVENTORY_CAPACITY) {
                        inventory_add(&inv, potion, slot - 1);
                        grid[player_y][player_x] = '.';
                        printf("Replaced slot %d with Magic Potion!\n", slot);
                    }
                }
            } else {
                inventory_add(&inv, potion, -1);
                grid[player_y][player_x] = '.';
                printf("Picked up Magic Potion into Inventory!\n");
            }
        }
        /* --- AKSES MODUL COMBAT (Event Tile 'E' atau 'S') --- */
        else if (move_status == 2 && (current_tile == 'E' || current_tile == 'S')) {
            int combat_result = start_combat(&player, current_tile);
            if (combat_result == COMBAT_WIN) {
                grid[player_y][player_x] = '.';
            } else if (combat_result == COMBAT_LOSE) {
                running = 0;
            }
        }
    }

    if (player.hp <= 0) {
        printf("\nGame Over!\n");
    } else {
        printf("\nThanks for playing!\n");
    }

    /* --- CLEANUP MODUL MAP & MEMORY TRACKER --- */
    free_map(grid, total_rows);
    printf("Active memory leaks: %d\n", memory_tracker_active_count());

    return 0;
}