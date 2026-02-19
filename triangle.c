#include "termgfx.h"

Point3d vertices[] = {
  {  0, -40,  0},  // 0: top
  {-40,  40, -25}, // 1: bottom-left-front
  { 40,  40, -25}, // 2: bottom-right-front
  {  0,  40,  40}, // 3: bottom-back
};

Edge edges[] = {
  {0, 1, COLOR_CYAN}, {0, 2, COLOR_CYAN}, {0, 3, COLOR_CYAN},
  {1, 2, COLOR_MAGENTA}, {2, 3, COLOR_MAGENTA}, {3, 1, COLOR_MAGENTA},
};

int main(int argc, char *argv[]) {
  Shape shape = {
    .vertices = vertices,
    .num_vertices = ARRAY_LEN(vertices),
    .edges = edges,
    .num_edges = ARRAY_LEN(edges),
    .z_offset = 200,
    .rotate_x = 0,
    .rotate_y = 1,
    .rotate_z = 0,
  };

  tg_run(&shape, argc, argv);
}
