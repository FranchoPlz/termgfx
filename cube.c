#include "termgfx.h"

// Cube vertices centered at origin
Point3d vertices[] = {
    {-30, -30, -30},  // 0: front-bottom-left
    { 30, -30, -30},  // 1: front-bottom-right
    { 30,  30, -30},  // 2: front-top-right
    {-30,  30, -30},  // 3: front-top-left
    {-30, -30,  30},  // 4: back-bottom-left
    { 30, -30,  30},  // 5: back-bottom-right
    { 30,  30,  30},  // 6: back-top-right
    {-30,  30,  30},  // 7: back-top-left
};

Edge edges[] = {
    // Front face (CYAN)
    {0, 1, COLOR_CYAN}, {1, 2, COLOR_CYAN}, {2, 3, COLOR_CYAN}, {3, 0, COLOR_CYAN},
    
    // Back face (GREEN)
    {4, 5, COLOR_GREEN}, {5, 6, COLOR_GREEN}, {6, 7, COLOR_GREEN}, {7, 4, COLOR_GREEN},
    
    // Connecting edges (YELLOW)
    {0, 4, COLOR_YELLOW}, {1, 5, COLOR_YELLOW}, {2, 6, COLOR_YELLOW}, {3, 7, COLOR_YELLOW},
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
