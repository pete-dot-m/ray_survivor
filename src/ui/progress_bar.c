#include "progress_bar.h"

/*
 * draw_progress_bar
 * Draws a progress bar at the specified position with the given width and
 * height.
 */
void draw_progress_bar(Vector2 position, float width, float height,
                       float progress, float total, Color fill_color,
                       Color background_color) {
  // Draw the background rectangle
  DrawRectangleV(position, (Vector2){width, height}, background_color);

  // Calculate the width of the filled portion based on progress
  float filled_width = width * (progress / total);

  // Draw the filled portion of the progress bar
  DrawRectangleV(position, (Vector2){filled_width, height}, fill_color);
  DrawRectangleLines(position.x, position.y, width, height, BLACK);
}
