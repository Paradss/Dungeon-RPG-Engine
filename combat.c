
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <ctype.h>
#include "combat.h"

/* Constant values used in the combat system */
#define POTION_HEAL   30
#define FLEE_CHANCE   50
#define DEFEND_BONUS  2

/* This function returns the bigger value between two integers */
static int max_int(int a, int b) {
    return a > b ? a : b;
}

/* This function calculates attack damage with random variation */
static int calculate_damage(int attack, int defense) {
    int base;
    int variance;

    base = attack - defense;
    /* Calculate base damage by subtracting defense from attack */

    variance = (rand() % 5) - 2;
    /* Random damage variation from -2 to +2 */

    return max_int(1, base + variance);
    /* Minimum damage is always 1 */
}

/* This function reads and processes the player's combat input */
static int read_choice(void) {
    char buffer[64];
    char *cursor;

    if (fgets(buffer, sizeof(buffer), stdin) == NULL) {
        return EOF;
    }
    /* Read input from the player */

    cursor = buffer;
    while (*cursor != '\0' && isspace((unsigned char)*cursor)) {
        cursor++;
    }
    /* Skip spaces at the beginning of the input */

    if (strchr(buffer, '\n') == NULL && !feof(stdin)) {
        int extra;
        while ((extra = getchar()) != '\n' && extra != EOF) {
        }
    }
    /* Clear extra input if the input is longer than the buffer */

    if (*cursor == '\0') {
        return '\0';
    }
    /* Return empty input if the player only enters spaces */

    return tolower((unsigned char)*cursor);
    /* Convert the command to lowercase */
}

/* This function displays the current player and enemy status */
static void print_status(const Fighter *player, const Fighter *enemy) {
    printf("\n----------------------------------------\n");
    printf("%-12s HP: %3d/%-3d\n", player->name, player->hp, player->max_hp);
    printf("%-12s HP: %3d/%-3d\n", enemy->name, enemy->hp, enemy->max_hp);
    printf("Potion: %d\n", player->potions);
    printf("----------------------------------------\n");
    /* Display names, current HP, maximum HP, and remaining potions */
}

/* This function initializes the random number generator */
void combat_init(void) {
    srand((unsigned int)time(NULL));
    /* Use current time as the random seed */
}

/* This function initializes all player attributes */
void init_player(Fighter *player, const char *name) {
    if (player == NULL) {
        return;
    }
    /* Stop if the player pointer is NULL */

    if (name == NULL || name[0] == '\0') {
        name = "Player";
    }
    /* Use Player as the default name if the name is empty */

    strncpy(player->name, name, NAME_LEN - 1);
    player->name[NAME_LEN - 1] = '\0';
    /* Copy the player name and make sure it ends with NULL */

    player->max_hp = 100;
    player->hp = player->max_hp;
    player->attack = 15;
    player->defense = 5;
    player->potions = 3;
    /* Set the player's starting statistics */
}

/* This function creates an enemy based on the map tile */
void create_enemy(Fighter *enemy, char tile) {
    if (enemy == NULL) {
        return;
    }
    /* Stop if the enemy pointer is NULL */

    if (tile == 'M') {
        strncpy(enemy->name, "Monster", NAME_LEN - 1);
        enemy->max_hp = 80;
        enemy->attack = 18;
        enemy->defense = 6;
        /* M tile creates a stronger Monster */
    } else {
        strncpy(enemy->name, "Enemy", NAME_LEN - 1);
        enemy->max_hp = 40;
        enemy->attack = 10;
        enemy->defense = 3;
        /* Other enemy tiles create a normal Enemy */
    }

    enemy->name[NAME_LEN - 1] = '\0';
    enemy->hp = enemy->max_hp;
    enemy->potions = 0;
    /* Set enemy's initial HP and potions */
}

/* Main combat function that handles the entire battle */
int start_combat(Fighter *player, char tile) {
    Fighter enemy;
    int defending;
    int damage;
    int turn_used;
    int choice;

    if (player == NULL) {
        return COMBAT_LOSE;
    }
    /* Stop combat if the player pointer is NULL */

    create_enemy(&enemy, tile);
    /* Create an enemy based on the tile type */

    printf("\n=== Combat started against %s! ===\n", enemy.name);

    /* Continue fighting while both player and enemy are alive */
    while (player->hp > 0 && enemy.hp > 0) {
        print_status(player, &enemy);
        printf("[A]ttack  [D]efend  [P]otion  [R]un\n> ");

        defending = 0;
        turn_used = 1;
        /* Reset defense and turn status at the beginning of each turn */

        choice = read_choice();
        /* Get the player's action */

        if (choice == EOF) {
            printf("\nInput ended. Leaving combat.\n");
            return COMBAT_FLEE;
        }
        /* Leave combat if input is closed */

        if (choice == 'a') {
            damage = calculate_damage(player->attack, enemy.defense);
            enemy.hp = max_int(0, enemy.hp - damage);
            printf("You attacked %s and dealt %d damage!\n", enemy.name, damage);
            /* Attack the enemy and reduce its HP */

        } else if (choice == 'd') {
            defending = 1;
            printf("You defended. The next damage is reduced.\n");
            /* Activate defense to reduce the enemy's next attack */

        } else if (choice == 'p') {
            int total_hp;

            if (player->potions <= 0) {
                printf("No potions left!\n");
                turn_used = 0;
                /* No potion available, so the turn is not used */

            } else {
                total_hp = player->hp + POTION_HEAL;
                /* Calculate HP after using a potion */

                if (total_hp > player->max_hp) {
                    printf("\n[WARNING] OVERHEAL TOXICITY!\n");
                    printf("Your body cannot handle excessive healing!\n");

                    player->hp = total_hp / 2;
                    /* If HP exceeds maximum HP, reduce total HP by half */

                    printf("Toxicity activated! HP reduced to half!\n");
                    printf("Current HP: %d/%d\n",
                        player->hp, player->max_hp);

                } else {
                    player->hp = total_hp;
                    /* Restore HP normally if it does not exceed maximum HP */

                    printf("You used a potion!\n");
                    printf("Current HP: %d/%d\n",
                        player->hp, player->max_hp);
                }

                player->potions--;
                /* Reduce the potion count after using one */
            }

        } else if (choice == 'r') {
            if ((rand() % 100) < FLEE_CHANCE) {
                printf("You escaped successfully!\n");
                return COMBAT_FLEE;
                /* Return COMBAT_FLEE if the escape succeeds */
            }
            printf("Failed to escape!\n");
            /* Enemy will attack if the escape fails */

        } else {
            printf("Invalid command.\n");
            turn_used = 0;
            /* Invalid command does not use the player's turn */
        }

        if (!turn_used) {
            continue;
        }
        /* Skip the enemy's turn if the player's action was not used */

        if (enemy.hp <= 0) {
            break;
        }
        /* Stop the battle if the enemy has been defeated */

        damage = calculate_damage(enemy.attack, player->defense);
        /* Calculate damage from the enemy's attack */

        if (defending) {
            damage = max_int(1, damage / DEFEND_BONUS);
        }
        /* Reduce incoming damage if the player is defending */

        player->hp = max_int(0, player->hp - damage);
        printf("%s attacked and dealt %d damage!\n", enemy.name, damage);
        /* Apply enemy damage to the player's HP */
    }

    if (player->hp <= 0) {
        printf("\nYou were defeated by %s...\n", enemy.name);
        return COMBAT_LOSE;
        /* Return COMBAT_LOSE if the player's HP reaches zero */
    }

    printf("\nYou defeated %s!\n", enemy.name);
    return COMBAT_WIN;
    /* Return COMBAT_WIN if the enemy's HP reaches zero */
}
