#include "termgfx.h"

Point3d vertices[] = {
  { 0, -60,  0},
  {-50,  0, -50}, { 50,  0, -50}, { 50,  0,  50}, {-50,  0,  50},
  {-30,  50, -30}, { 30,  50, -30}, { 30,  50,  30}, {-30,  50,  30},
};

Edge edges[] = {
  {0, 1, COLOR_CYAN}, {0, 2, COLOR_CYAN}, {0, 3, COLOR_CYAN}, {0, 4, COLOR_CYAN},
  {1, 2, COLOR_MAGENTA}, {2, 3, COLOR_MAGENTA}, {3, 4, COLOR_MAGENTA}, {4, 1, COLOR_MAGENTA},
  {1, 5, COLOR_YELLOW}, {2, 6, COLOR_YELLOW}, {3, 7, COLOR_YELLOW}, {4, 8, COLOR_YELLOW},
  {5, 6, COLOR_GREEN}, {6, 7, COLOR_GREEN}, {7, 8, COLOR_GREEN}, {8, 5, COLOR_GREEN},
};

int main(int argc, char *argv[]) {
  Shape shape = {
    .vertices = vertices,
    .num_vertices = ARRAY_LEN(vertices),
    .edges = edges,
    .num_edges = ARRAY_LEN(edges),
    .z_offset = 200,
    .rotate_x = 1,
    .rotate_y = 2,
    .rotate_z = 0,
  };

  tg_run(&shape, argc, argv);
}
