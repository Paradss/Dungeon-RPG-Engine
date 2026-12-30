
#include <stdio.h>
#include <string.h>
#include "memory_tracker.h"
#include "map.h"
#include "engine.h"
#include "combat.h"
#include "inventory.h"

static void find_player_start(
    char **grid, int rows, int cols, int *px, int *py
) {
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

static void render_map(
    char **grid, int rows, int cols, int px, int py
) {
    int r, c;
    char tile;

    printf("\n=== Dungeon Map ===\n");

    for (r = 0; r < rows; r++) {
        for (c = 0; c < cols; c++) {
            if (r == py && c == px) {
                printf("\033[1;32mP\033[0m");
                continue;
            }

            tile = grid[r][c];

            switch (tile) {
                case '#':
                    printf("\033[1;37m#\033[0m");
                    break;
                case 'E':
                    printf("\033[1;31mE\033[0m");
                    break;
                case 'S':
                    printf("\033[1;35mS\033[0m");
                    break;
                case 'M':
                    printf("\033[1;33mM\033[0m");
                    break;
                case 'L':
                    printf("\033[1;36mL\033[0m");
                    break;
                case 'W':
                    printf("\033[1;34mW\033[0m");
                    break;
                case 'H':
                    printf("\033[1;36mH\033[0m");
                    break;
                default:
                    putchar(tile);
                    break;
            }
        }

        putchar('\n');
    }

    printf("\033[0m");
}

static char item_to_tile(Item item) {
    switch (item.type) {
        case ITEM_POTION:
            return 'M';
        case ITEM_ELIXIR:
            return 'L';
        case ITEM_SWORD_BOOST:
            return 'W';
        case ITEM_SHIELD_BOOST:
            return 'H';
        default:
            return '.';
    }
}

static int tile_to_item(char tile, Item *item) {
    if (item == NULL) {
        return 0;
    }

    item->value = 0;
    item->age = 0;

    switch (tile) {
        case 'M':
            item->type = ITEM_POTION;
            strcpy(item->name, "Magic Potion");
            item->value = 30;
            break;

        case 'L':
            item->type = ITEM_ELIXIR;
            strcpy(item->name, "Elixir");
            item->value = 50;
            break;

        case 'W':
            item->type = ITEM_SWORD_BOOST;
            strcpy(item->name, "Sword Boost");
            item->value = 5;
            break;

        case 'H':
            item->type = ITEM_SHIELD_BOOST;
            strcpy(item->name, "Shield Boost");
            item->value = 5;
            break;

        default:
            item->type = ITEM_NONE;
            item->name[0] = '\0';
            return 0;
    }

    return 1;
}

int main(void) {
    char **grid;
    char map_filename[64];
    char cmd[16];
    char direction;
    char current_tile;

    int total_rows, total_cols;
    int player_x, player_y;
    int running, map_choice;
    int step, move_status;
    int ch, slot, combat_result;
    int command_valid;

    Fighter player;
    Inventory inv;

    grid = NULL;
    total_rows = 0;
    total_cols = 0;
    player_x = 1;
    player_y = 1;
    running = 1;

    printf("=================================\n");
    printf("       TERMINAL DUNGEON RPG\n");
    printf("=================================\n");

    printf("\nSelect Dungeon Map:\n");
    printf("1. Standard Dungeon\n");
    printf("2. Irregular Cave\n");
    printf("Choose map: ");

    if (scanf("%d", &map_choice) != 1) {
        printf("Invalid input!\n");
        print_memory_report();
        return 1;
    }

    while ((ch = getchar()) != '\n' && ch != EOF) {
    }

    if (map_choice == 1) {
        strcpy(map_filename, "tutorial.map");
    } else if (map_choice == 2) {
        strcpy(map_filename, "level1.map");
    } else {
        printf("Invalid map selection!\n");
        print_memory_report();
        return 1;
    }

    if (!load_map(
            map_filename,
            &grid,
            &total_rows,
            &total_cols)) {
        printf("Failed to load map!\n");
        free_map(grid, total_rows);
        print_memory_report();
        return 1;
    }

    printf("\nLoading %s...\n", map_filename);

    find_player_start(
        grid, total_rows, total_cols,
        &player_x, &player_y
    );

    combat_init();
    init_player(&player, "Adventurer");
    inventory_init(&inv);

    while (running && player.hp > 0) {

        render_map(
            grid, total_rows, total_cols,
            player_x, player_y
        );

        printf(
            "\nHP: %d/%d | ATK: %d | DEF: %d | Combat Potions: %d | Bag: %d/%d\n",
            player.hp, player.max_hp,
            player.attack, player.defense,
            player.potions, inv.count,
            INVENTORY_CAPACITY
        );

        printf(
            "\nMove (e.g. ssdd, sssswd), Inventory (i), Use Item (u), Quit (q): "
        );

        if (scanf("%15s", cmd) != 1) {
            break;
        }

        while ((ch = getchar()) != '\n' && ch != EOF) {
        }

        if (strcmp(cmd, "q") == 0 ||
            strcmp(cmd, "Q") == 0) {
            running = 0;
            continue;
        }

        if (strcmp(cmd, "i") == 0 ||
            strcmp(cmd, "I") == 0) {
            inventory_print(&inv);
            continue;
        }

        if (strcmp(cmd, "u") == 0 ||
            strcmp(cmd, "U") == 0) {

            if (inv.count == 0) {
                printf("Inventory is empty!\n");
                continue;
            }

            inventory_print(&inv);

            printf("Choose slot to use (1-%d): ",
                   INVENTORY_CAPACITY);

            if (scanf("%d", &slot) != 1) {
                printf("Invalid input!\n");

                while ((ch = getchar()) != '\n' && ch != EOF) {
                }

                continue;
            }

            while ((ch = getchar()) != '\n' && ch != EOF) {
            }

            if (inventory_use_item(
                    &inv, slot - 1,
                    &player.hp, player.max_hp,
                    &player.attack, &player.defense)) {
                printf("Item used!\n");
            } else {
                printf("Invalid slot!\n");
            }

            continue;
        }

        /* Validate complete movement sequence */

        command_valid = 1;

        for (step = 0; cmd[step] != '\0'; step++) {

            if (cmd[step] >= 'A' &&
                cmd[step] <= 'Z') {
                cmd[step] =
                    cmd[step] + ('a' - 'A');
            }

            if (cmd[step] != 'w' &&
                cmd[step] != 'a' &&
                cmd[step] != 's' &&
                cmd[step] != 'd') {
                command_valid = 0;
                break;
            }
        }

        if (!command_valid) {
            printf("Invalid movement command!\n");
            continue;
        }

        /* Execute movement sequence */

        for (step = 0; cmd[step] != '\0'; step++) {

            direction = cmd[step];

            move_status = process_movement(
                grid,
                total_rows,
                total_cols,
                &player_x,
                &player_y,
                direction
            );

            if (move_status == 0) {
                printf("Blocked! Remaining movements cancelled.\n");
                break;
            }

            current_tile = grid[player_y][player_x];

            /* Item pickup and map-squeezing */

            {
                Item new_item;
                Item dropped_item;

                if (tile_to_item(current_tile, &new_item)) {

                    if (inventory_is_full(&inv)) {

                        if (inventory_add_drop_oldest(
                                &inv,
                                new_item,
                                &dropped_item)) {

                            grid[player_y][player_x] =
                                item_to_tile(dropped_item);

                            printf("\n[MAP-SQUEEZING]\n");
                            printf("Oldest item dropped: %s\n",
                                   dropped_item.name);
                            printf("New item collected: %s\n",
                                   new_item.name);
                            printf("Dropped item returned to the map!\n");
                        }

                    } else {

                        if (inventory_add(&inv, new_item, -1)) {
                            grid[player_y][player_x] = '.';

                            printf("\nItem collected: %s\n",
                                   new_item.name);
                        }
                    }
                }
            }

            /* Combat */

            if (move_status == 2 &&
                (current_tile == 'E' ||
                 current_tile == 'S')) {

                combat_result = start_combat(
                    &player, current_tile
                );

                if (combat_result == COMBAT_WIN) {
                    grid[player_y][player_x] = '.';
                    printf("Enemy defeated!\n");

                } else if (combat_result == COMBAT_LOSE) {
                    running = 0;
                }

                break;
            }

            if (player.hp <= 0) {
                running = 0;
                break;
            }
        }
    }

    if (player.hp <= 0) {
        printf("\nGame Over!\n");
    } else {
        printf("\nThanks for playing!\n");
    }

    free_map(grid, total_rows);
    print_memory_report();

    return 0;
}
