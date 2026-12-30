
#ifndef INVENTORY_H
#define INVENTORY_H

#define INVENTORY_CAPACITY 5

typedef enum {
    ITEM_NONE,
    ITEM_POTION,
    ITEM_ELIXIR,
    ITEM_SWORD_BOOST,
    ITEM_SHIELD_BOOST
} ItemType;

typedef struct {
    ItemType type;
    char name[32];
    int value;
    unsigned long age;
} Item;

typedef struct {
    Item items[INVENTORY_CAPACITY];
    int count;
    unsigned long next_age;
} Inventory;

void inventory_init(Inventory *inv);

int inventory_is_full(const Inventory *inv);

int inventory_add(Inventory *inv, Item item, int replace_index);

int inventory_add_drop_oldest(
    Inventory *inv,
    Item item,
    Item *dropped
);

int inventory_use_item(
    Inventory *inv,
    int slot_index,
    int *hp,
    int max_hp,
    int *atk,
    int *def
);

void inventory_print(const Inventory *inv);

#endif
