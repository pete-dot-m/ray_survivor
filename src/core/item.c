#include "item.h"
#include "raylib.h"
#include <limits.h>

static void _draw_item(const Item *item) {
  switch (item->type) {
  case ITEM_XP:
    DrawPoly(item->position, 4, 5.0f, 45.0f, GREEN);
    break;
  default:
    break;
  }
}

void items_update(GameState *game, float delta_time) {
  for (int i = 0; i < game->item_count; i++) {
    Item *item = &game->items[i];

    if (item->lifetime == INT_MAX)
      continue;

    item->lifetime -= delta_time;

    if (item->lifetime <= 0) {
      // Remove the item by swapping it with the last item in the array
      game->items[i] = game->items[game->item_count - 1];
      game->item_count--;
      i--; // Stay on the same index to check the swapped item
    }
  }
}

void items_draw(const GameState *game) {
  for (int i = 0; i < game->item_count; i++) {
    _draw_item(&game->items[i]);
  }
}
