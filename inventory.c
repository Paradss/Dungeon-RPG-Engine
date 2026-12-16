#include <stdio.h>
#include "inventory.h"

void inventory_init(Inventory *inv) {
    int i;
    if (!inv) {
        return;
    }
    inv->count = 0;
    for (i = 0; i < INVENTORY_CAPACITY; i++) {
        inv->items[i].type = ITEM_NONE;
        inv->items[i].name[0] = '\0';
        inv->items[i].value = 0;
    }
}

int inventory_is_full(const Inventory *inv) {
    if (!inv) {
        return 1;
    }
    return inv->count >= INVENTORY_CAPACITY;
}

int inventory_add(Inventory *inv, Item item, int replace_index) {
    int i;
    if (!inv || item.type == ITEM_NONE) {
        return 0;
    }
    if (inv->count < INVENTORY_CAPACITY) {
        for (i = 0; i < INVENTORY_CAPACITY; i++) {
            if (inv->items[i].type == ITEM_NONE) {
                inv->items[i] = item;
                inv->count++;
                return 1;
            }
        }
    }
    if (replace_index >= 0 && replace_index < INVENTORY_CAPACITY) {
        inv->items[replace_index] = item;
        return 1;
    }
    return 0;
}

int inventory_use_item(Inventory *inv, int slot_index, int *hp, int max_hp, int *atk, int *def) {
    Item chosen;
    int total_hp;
    int excess;

    if (!inv || slot_index < 0 || slot_index >= INVENTORY_CAPACITY) {
        return 0;
    }
    chosen = inv->items[slot_index];
    if (chosen.type == ITEM_NONE) {
        return 0;
    }
    if (chosen.type == ITEM_POTION || chosen.type == ITEM_ELIXIR) {
        if (hp && max_hp > 0) {
            total_hp = *hp + chosen.value;
            if (total_hp > max_hp) {
                excess = total_hp - max_hp;
                *hp = max_hp - excess;
                if (*hp < 0) {
                    *hp = 0;
                }
            } else {
                *hp = total_hp;
            }
        }
    } else if (chosen.type == ITEM_SWORD_BOOST) {
        if (atk) {
            *atk += chosen.value;
        }
    } else if (chosen.type == ITEM_SHIELD_BOOST) {
        if (def) {
            *def += chosen.value;
        }
    }
    inv->items[slot_index].type = ITEM_NONE;
    inv->items[slot_index].name[0] = '\0';
    inv->items[slot_index].value = 0;
    if (inv->count > 0) {
        inv->count--;
    }
    return 1;
}

void inventory_print(const Inventory *inv) {
    int i;
    if (!inv) {
        return;
    }
    printf("\n=== Inventory (%d/%d) ===\n", inv->count, INVENTORY_CAPACITY);
    for (i = 0; i < INVENTORY_CAPACITY; i++) {
        if (inv->items[i].type == ITEM_NONE) {
            printf("[%d] <Empty>\n", i + 1);
        } else {
            printf("[%d] %s (+%d)\n", i + 1, inv->items[i].name, inv->items[i].value);
        }
    }
}