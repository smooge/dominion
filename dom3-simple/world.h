/* for now we hardcode some parameters and define some maximum values;
   later we will move to arbitrary length names and variable size
   lists for nations and sectors */
#define NAMELEN 100
#define XMAX 30
#define YMAX 20
#define N_NATIONS 4

struct s_sector {
  int x;
  int y;
  int altitude;
  int owner;
};
typedef struct s_sector Sector;

struct s_nation {
  int id;
  char name[NAMELEN];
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

