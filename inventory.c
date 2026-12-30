
#include <stdio.h>
#include "inventory.h"

void inventory_init(Inventory *inv) {
    int i;

    if (inv == NULL) {
        return;
    }

    inv->count = 0;
    inv->next_age = 0;

    for (i = 0; i < INVENTORY_CAPACITY; i++) {
        inv->items[i].type = ITEM_NONE;
        inv->items[i].name[0] = '\0';
        inv->items[i].value = 0;
        inv->items[i].age = 0;
    }
}

int inventory_is_full(const Inventory *inv) {
    if (inv == NULL) {
        return 1;
    }

    return inv->count >= INVENTORY_CAPACITY;
}

int inventory_add(Inventory *inv, Item item, int replace_index) {
    int i;

    if (inv == NULL || item.type == ITEM_NONE) {
        return 0;
    }

    if (inv->count < INVENTORY_CAPACITY) {
        for (i = 0; i < INVENTORY_CAPACITY; i++) {
            if (inv->items[i].type == ITEM_NONE) {
                item.age = inv->next_age++;
                inv->items[i] = item;
                inv->count++;
                return 1;
            }
        }
    }

    if (replace_index >= 0 &&
        replace_index < INVENTORY_CAPACITY &&
        inv->items[replace_index].type != ITEM_NONE) {

        item.age = inv->next_age++;
        inv->items[replace_index] = item;

        return 1;
    }

    return 0;
}

int inventory_add_drop_oldest(
    Inventory *inv,
    Item item,
    Item *dropped
) {
    int i;
    int oldest_index;

    if (inv == NULL ||
        item.type == ITEM_NONE ||
        dropped == NULL) {
        return 0;
    }

    if (inv->count < INVENTORY_CAPACITY) {
        if (inventory_add(inv, item, -1)) {
            dropped->type = ITEM_NONE;
            dropped->name[0] = '\0';
            dropped->value = 0;
            dropped->age = 0;
            return 1;
        }

        return 0;
    }

    oldest_index = 0;

    for (i = 1; i < INVENTORY_CAPACITY; i++) {
        if (inv->items[i].age <
            inv->items[oldest_index].age) {
            oldest_index = i;
        }
    }

    *dropped = inv->items[oldest_index];

    item.age = inv->next_age++;
    inv->items[oldest_index] = item;

    return 1;
}

int inventory_use_item(
    Inventory *inv,
    int slot_index,
    int *hp,
    int max_hp,
    int *atk,
    int *def
) {
    Item chosen;
    int total_hp;

    if (inv == NULL ||
        slot_index < 0 ||
        slot_index >= INVENTORY_CAPACITY) {
        return 0;
    }

    chosen = inv->items[slot_index];

    if (chosen.type == ITEM_NONE) {
        return 0;
    }

    if (chosen.type == ITEM_POTION ||
        chosen.type == ITEM_ELIXIR) {

        if (hp != NULL && max_hp > 0) {
            total_hp = *hp + chosen.value;

            if (total_hp > max_hp) {
                printf("\n[WARNING] OVERHEAL TOXICITY!\n");
                printf("Excessive healing has poisoned you!\n");

                *hp = total_hp / 2;

                printf("Your HP has been reduced to half!\n");
                printf("Current HP: %d/%d\n", *hp, max_hp);
            } else {
                *hp = total_hp;

                printf("HP restored: %d/%d\n", *hp, max_hp);
            }
        }

    } else if (chosen.type == ITEM_SWORD_BOOST) {

        if (atk != NULL) {
            *atk += chosen.value;
            printf("Attack increased by %d!\n", chosen.value);
        }

    } else if (chosen.type == ITEM_SHIELD_BOOST) {

        if (def != NULL) {
            *def += chosen.value;
            printf("Defense increased by %d!\n", chosen.value);
        }
    }

    inv->items[slot_index].type = ITEM_NONE;
    inv->items[slot_index].name[0] = '\0';
    inv->items[slot_index].value = 0;
    inv->items[slot_index].age = 0;

    if (inv->count > 0) {
        inv->count--;
    }

    return 1;
}

void inventory_print(const Inventory *inv) {
    int i;

    if (inv == NULL) {
        return;
    }

    printf("\n=== Inventory (%d/%d) ===\n",
           inv->count,
           INVENTORY_CAPACITY);

    for (i = 0; i < INVENTORY_CAPACITY; i++) {

        if (inv->items[i].type == ITEM_NONE) {
            printf("[%d] <Empty>\n", i + 1);
        } else {
            printf("[%d] %-20s Value: %d | Age: %lu\n",
                   i + 1,
                   inv->items[i].name,
                   inv->items[i].value,
                   inv->items[i].age);
        }
    }
}
