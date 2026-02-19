#include "termgfx.h"
#include <errno.h>
#include <limits.h>
#include <string.h>

static Rotation trig_table[24] = {
  {0, 100},   {26, 97},   {50, 87},   {71, 71},
  {87, 50},   {97, 26},   {100, 0},   {97, -26},
  {87, -50},  {71, -71},  {50, -87},  {26, -97},
  {0, -100},  {-26, -97}, {-50, -87}, {-71, -71},
  {-87, -50}, {-97, -26}, {-100, 0},  {-97, 26},
  {-87, 50},  {-71, 71},  {-50, 87},  {-26, 97},
};

static int parse_arg(char *arg) {
  char *p;
  errno = 0;
  if (strlen(arg) == 0) return 0;

  long val = strtol(arg, &p, 10);
  if (*p != '\0' || errno != 0) return 0;
  if (val < INT_MIN || val > INT_MAX) return 0;

  return (int)val;
}

void tg_init(void) {
    printf("\033[?25l");
    CLEAR();
}

void tg_shutdown(void) {
    printf("\033[?25h");
    printf(COLOR_RESET);
}

void tg_draw(int x, int y, const char* text, const char* color) {
    GOTO_XY(x, y);
    if (color && color[0] != '\0') {
        printf("%s%s%s", color, text, COLOR_RESET);
    } else {
        printf("%s", text);
    }
    fflush(stdout);
}

void tg_point(Point2d p, const char *color) {
    tg_draw(p.x, p.y, "•", color);
}

void tg_line(Point2d p1, Point2d p2, int rows, int cols, const char *color) {
    int dx = abs(p2.x - p1.x);
    int dy = abs(p2.y - p1.y);
    int sx = (p1.x < p2.x) ? 1 : -1;
    int sy = (p1.y < p2.y) ? 1 : -1;
    int err = dx - dy;

    const char* ch;
    if (dx == 0)
        ch = "|";
    else if (dy == 0)
        ch = "-";
    else {
        int slope_positive = (sx == sy);
        ch = slope_positive ? "\\" : "/";
    }

    Point2d current = p1;
    
    while (1) {
        int x = current.x < 1 ? 1 : (current.x > cols ? cols : current.x);
        int y = current.y < 1 ? 1 : (current.y > rows ? rows : current.y);
        tg_draw(x, y, ch, color);
        
        if (current.x == p2.x && current.y == p2.y) break;
        
        int e2 = 2 * err;
        if (e2 > -dy) { 
            err -= dy; 
            current.x += sx; 
        }
        if (e2 < dx) { 
            err += dx; 
            current.y += sy; 
        }
    }
}

Point3d tg_rotate_x(Point3d *p, Rotation r, int scale) {
    return (Point3d){
        p->x,
        (p->y * r.cos_theta - p->z * r.sin_theta) / scale,
        (p->y * r.sin_theta + p->z * r.cos_theta) / scale
    };
}

Point3d tg_rotate_y(Point3d *p, Rotation r, int scale) {
    return (Point3d){
        (p->x * r.cos_theta + p->z * r.sin_theta) / scale,
        p->y,
        (-p->x * r.sin_theta + p->z * r.cos_theta) / scale
    };
}

Point3d tg_rotate_z(Point3d *p, Rotation r, int scale) {
    return (Point3d){
        (p->x * r.cos_theta - p->y * r.sin_theta) / scale,
        (p->x * r.sin_theta + p->y * r.cos_theta) / scale,
        p->z
    };
}

Point2d tg_project(Point3d *p, int rows, int cols, int scale) {
    int z = p->z < 1 ? 1 : p->z;
    return (Point2d){
        (p->x * scale / z) + cols / 2,
        (p->y * scale / z) / 2 + rows / 2
    };
}

void tg_run(Shape *shape, int argc, char *argv[]) {
    struct winsize ws;
    ioctl(STDOUT_FILENO, TIOCGWINSZ, &ws);
    int rows = ws.ws_row;
    int cols = ws.ws_col;

    int projection_scale = 100;
    if (argc > 1) {
        int val = parse_arg(argv[1]);
        if (val != 0) projection_scale = val;
    }

    int frame_delay = 100000;
    if (argc > 2) {
        int val = parse_arg(argv[2]);
        if (val > 0) frame_delay = 1000000 / val;
    }

    int num_angles = ARRAY_LEN(trig_table);

    tg_init();

    int ax = 0, ay = 0, az = 0;

    while (1) {
        CLEAR();

        Rotation rx = trig_table[ax % num_angles];
        Rotation ry = trig_table[ay % num_angles];
        Rotation rz = trig_table[az % num_angles];

        for (int i = 0; i < shape->num_edges; i++) {
            int v1 = shape->edges[i].v1;
            int v2 = shape->edges[i].v2;

            Point3d p1 = shape->vertices[v1];
            Point3d p2 = shape->vertices[v2];

            if (shape->rotate_x) {
                p1 = tg_rotate_x(&p1, rx, ROTATION_SCALE);
                p2 = tg_rotate_x(&p2, rx, ROTATION_SCALE);
            }
            if (shape->rotate_y) {
                p1 = tg_rotate_y(&p1, ry, ROTATION_SCALE);
                p2 = tg_rotate_y(&p2, ry, ROTATION_SCALE);
            }
            if (shape->rotate_z) {
                p1 = tg_rotate_z(&p1, rz, ROTATION_SCALE);
                p2 = tg_rotate_z(&p2, rz, ROTATION_SCALE);
            }

            p1.z += shape->z_offset;
            p2.z += shape->z_offset;

            Point2d tp1 = tg_project(&p1, rows, cols, projection_scale);
            Point2d tp2 = tg_project(&p2, rows, cols, projection_scale);

            tg_line(tp1, tp2, rows, cols, shape->edges[i].color);
        }

        usleep(frame_delay);
        ax += shape->rotate_x;
        ay += shape->rotate_y;
        az += shape->rotate_z;
    }

    tg_shutdown();
}
