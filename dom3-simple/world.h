/* for now we hardcode some parameters and define some maximum values;
   later we will move to arbitrary length names and variable size
   lists for nations and sectors */
#define NAMELEN 100
#define XMAX 100
#define YMAX 30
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
