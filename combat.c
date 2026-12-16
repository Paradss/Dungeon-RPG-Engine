#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "combat.h"

#define POTION_HEAL   30
#define FLEE_CHANCE   50   /* percent */
#define DEFEND_BONUS  2    /* damage divisor while defending */

static int min_int(int a, int b) {
    return a < b ? a : b;
}

static int max_int(int a, int b) {
    return a > b ? a : b;
}

/* Calculate damage: attack - defense, plus random variation from -2 to +2, minimum 1. */
static int calculate_damage(int attack, int defense) {
    int base;
    int variance;

    base = attack - defense;
    variance = (rand() % 5) - 2;
    return max_int(1, base + variance);
}

/* Safely read one command character.
 * Returns: a lowercase character, '\0' for a blank line, or EOF when input ends. */
static int read_choice(void) {
    char buffer[64];
    char *cursor;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return EOF;
    }

    cursor = buffer;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }

    /* Discard the rest of the line if it is longer than the buffer. */
    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int extra;
        while ((extra = getchar()) != '\n' && extra != EOF) {
        }
    }

    if (*cursor == '\0') {
        return '\0';
    }
    return tolower((unsigned char)*cursor);
}

static void print_status(const Fighter *player, const Fighter *enemy) {
    printf("\n----------------------------------------\n");
    printf("%-12s HP: %3d/%-3d\n", player->name, player->hp, player->max_hp);
    printf("%-12s HP: %3d/%-3d\n", enemy->name, enemy->hp, enemy->max_hp);
    printf("Potion: %d\n", player->potions);
    printf("----------------------------------------\n");
}

void combat_init(void) {
    srand((unsigned int)time(NULL));
}

void init_player(Fighter *player, const char *name) {
    if (player == NULL) {
        return;
    }
    if (name == NULL || name[0] == '\0') {
        name = "Player";
    }
    strncpy(player->name, name, NAME_LEN - 1);
    player->name[NAME_LEN - 1] = '\0';
    player->max_hp = 100;
    player->hp = player->max_hp;
    player->attack = 15;
    player->defense = 5;
    player->potions = 3;
}

void create_enemy(Fighter *enemy, char tile) {
    if (enemy == NULL) {
        return;
    }

    if (tile == 'M') {
        strncpy(enemy->name, "Monster", NAME_LEN - 1);
        enemy->max_hp = 80;
        enemy->attack = 18;
        enemy->defense = 6;
    } else {
        strncpy(enemy->name, "Enemy", NAME_LEN - 1);
        enemy->max_hp = 40;
        enemy->attack = 10;
        enemy->defense = 3;
    }
    enemy->name[NAME_LEN - 1] = '\0';
    enemy->hp = enemy->max_hp;
    enemy->potions = 0;
}

int start_combat(Fighter *player, char tile) {
    Fighter enemy;
    int defending;
    int damage;
    int healed;
    int turn_used;
    int choice;

    if (player == NULL) {
        return COMBAT_LOSE;
    }

    create_enemy(&enemy, tile);
    printf("\n=== Combat started against %s! ===\n", enemy.name);

    while (player->hp > 0 && enemy.hp > 0) {
        print_status(player, &enemy);
        printf("[A]ttack  [D]efend  [P]otion  [R]un\n> ");

        defending = 0;
        turn_used = 1;
        choice = read_choice();

        if (choice == EOF) {
            printf("\nInput ended. Leaving combat.\n");
            return COMBAT_FLEE;
        }

        if (choice == 'a') {
            damage = calculate_damage(player->attack, enemy.defense);
            enemy.hp = max_int(0, enemy.hp - damage);
            printf("You attacked %s and dealt %d damage!\n", enemy.name, damage);
        } else if (choice == 'd') {
            defending = 1;
            printf("You defended. The next damage is reduced.\n");
        } else if (choice == 'p') {
            if (player->potions <= 0) {
                printf("No potions left!\n");
                turn_used = 0;
            } else if (player->hp >= player->max_hp) {
                printf("HP is already full!\n");
                turn_used = 0;
            } else {
                healed = min_int(POTION_HEAL, player->max_hp - player->hp);
                player->hp += healed;
                player->potions--;
                printf("You used a potion and recovered %d HP.\n", healed);
            }
        } else if (choice == 'r') {
            if ((rand() % 100) < FLEE_CHANCE) {
                printf("You escaped successfully!\n");
                return COMBAT_FLEE;
            }
            printf("Failed to escape!\n");
        } else {
            printf("Invalid command.\n");
            turn_used = 0;
        }

        if (!turn_used) {
            continue; /* The turn is not consumed; the enemy does not attack. */
        }

        if (enemy.hp <= 0) {
            break;
        }

        /* Enemy's turn */
        damage = calculate_damage(enemy.attack, player->defense);
        if (defending) {
            damage = max_int(1, damage / DEFEND_BONUS);
        }
        player->hp = max_int(0, player->hp - damage);
        printf("%s attacked and dealt %d damage!\n", enemy.name, damage);
    }

    if (player->hp <= 0) {
        printf("\nYou were defeated by %s...\n", enemy.name);
        return COMBAT_LOSE;
    }

    printf("\nYou defeated %s!\n", enemy.name);
    return COMBAT_WIN;
}
