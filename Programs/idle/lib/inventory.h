#ifndef INVENTORY_H_
#define INVENTORY_H_
#include <raylib.h>

typedef enum ItemType { Factory = 0, Upgrade, Pipe, Treadmill, Quest } ItemType;

typedef struct
{
    ItemType itemType;
    Texture2D itemTexture;
    int count;
    int row;
    int col;
} Slot;

void DrawInventory(Slot* Items, int Items_Num);


#endif // INVENTORY_H_