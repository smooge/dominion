/* for now we hardcode some parameters and define some maximum values;
   later we will move to arbitrary length names and variable size
   lists for nations and sectors */
#define NAMELEN 100
#define XMAX 30
#define YMAX 20
#define N_NATIONS 4

struct s_point {
  int x;
  int y;
};
typedef struct s_point Point;

struct s_sector {
  int x;
  int y;
  int altitude;
  int owner;
  int pop;
};
typedef struct s_sector Sector;

struct s_nation {
  int id;
  char name[NAMELEN];
  Point capital;
  int n_points;
  Point *point_list;
};
typedef struct s_nation Nation;

struct s_world {
  int xdim, ydim;
  Sector sect_list[XMAX][YMAX];
  int n_nations;
  Nation nations[N_NATIONS];
};
typedef struct s_world World;

/* function prototypes */
void world_write(World *the_world, char *filename);
World *world_read(char *filename);
void world_print_nation(World *the_world);
void world_print_altitude(World *the_world);
int nation_name2id(World *the_world, char *nation_name);
void point_renorm(World *worldp, int *xp, int *yp);
Point point2rel_point(World *worldp, int nation_id, Point p);
Point rel_point2point(World *worldp, int nation_id, Point rel_point);
