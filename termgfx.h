#ifndef TERMGFX_H
#define TERMGFX_H

#include <stdio.h>
#include <stdlib.h>
#include <sys/ioctl.h>
#include <unistd.h>

#define COLOR_RESET   "\033[0m"
#define COLOR_BOLD    "\033[1m"
#define COLOR_UNDER   "\033[4m"
#define COLOR_BLINK   "\033[5m"

#define COLOR_BLACK   "\033[30m"
#define COLOR_RED     "\033[31m"  
#define COLOR_GREEN   "\033[32m"
#define COLOR_YELLOW  "\033[33m"
#define COLOR_BLUE    "\033[34m"
#define COLOR_MAGENTA "\033[35m"
#define COLOR_CYAN    "\033[36m"
#define COLOR_WHITE   "\033[37m"

#define COLOR_BOLD_BLACK   "\033[1;30m"
#define COLOR_BOLD_RED     "\033[1;31m"
#define COLOR_BOLD_GREEN   "\033[1;32m"
#define COLOR_BOLD_YELLOW  "\033[1;33m"
#define COLOR_BOLD_BLUE    "\033[1;34m"
#define COLOR_BOLD_MAGENTA "\033[1;35m"
#define COLOR_BOLD_CYAN    "\033[1;36m"
#define COLOR_BOLD_WHITE   "\033[1;37m"

#define BG_BLACK   "\033[40m"
#define BG_RED     "\033[41m"
#define BG_GREEN   "\033[42m"
#define BG_YELLOW  "\033[43m"
#define BG_BLUE    "\033[44m"
#define BG_MAGENTA "\033[45m"
#define BG_CYAN    "\033[46m"
#define BG_WHITE   "\033[47m"

#define CLEAR_SCREEN  "\033[2J\033[H"
#define CLEAR() printf(CLEAR_SCREEN)
#define GOTO_XY(x, y) printf("\033[%d;%dH", y, x)

#define ARRAY_LEN(arr) (sizeof(arr)/sizeof((arr)[0]))

#define ROTATION_SCALE 100
#define MAX_EDGES 64

typedef struct {
  int x;
  int y;
} Point2d;

typedef struct {
  int x;
  int y;
  int z;
} Point3d;

typedef struct {
  int sin_theta, cos_theta;
} Rotation;

typedef struct {
  int v1, v2;
  const char *color;
} Edge;

typedef struct {
  Point3d *vertices;
  int num_vertices;
  Edge *edges;
  int num_edges;
  int z_offset;
  int rotate_x;
  int rotate_y;
  int rotate_z;
} Shape;

void tg_init(void);
void tg_shutdown(void);
void tg_draw(int x, int y, const char* text, const char* color);
void tg_point(Point2d p, const char *color);
void tg_line(Point2d p1, Point2d p2, int rows, int cols, const char *color);
Point3d tg_rotate_x(Point3d *p, Rotation r, int scale);
Point3d tg_rotate_y(Point3d *p, Rotation r, int scale);
Point3d tg_rotate_z(Point3d *p, Rotation r, int scale);
Point2d tg_project(Point3d *p, int rows, int cols, int scale);
void tg_run(Shape *shape, int argc, char *argv[]);

#endif
