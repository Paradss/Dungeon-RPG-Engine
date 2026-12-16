#ifndef COMBAT_H
#define COMBAT_H

#define NAME_LEN 32

#define COMBAT_LOSE 0
#define COMBAT_WIN  1
#define COMBAT_FLEE 2

typedef struct {
    char name[NAME_LEN];
    int hp;
    int max_hp;
    int attack;
    int defense;
    int potions;
} Fighter;

/* Seed the random number generator (call once at the start of main). */
void combat_init(void);

/* Initialize the player with default values. */
void init_player(Fighter *player, const char *name);

/* Create an enemy based on the grid tile: 'E' = regular enemy, 'M' = monster/boss. */
void create_enemy(Fighter *enemy, char tile);

/* Run combat until it ends.
 * Returns: COMBAT_WIN, COMBAT_LOSE, or COMBAT_FLEE. */
int start_combat(Fighter *player, char tile);

#endif