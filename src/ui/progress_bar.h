#pragma once

#include "raylib.h"

void draw_progress_bar(Vector2 position, float width, float height,
                       float progress, float total, Color fill_color,
                       Color background_color);
