#include <stdio.h>
#include <string.h>
#include <math.h>

#include "world.h"

int main(int argc, char *argv[])
{
  int i, j;

  World the_world;

  /* set basic world parameters */
  the_world.xdim = XMAX;
  the_world.ydim = YMAX;
  the_world.n_nations = N_NATIONS;
  /* fill out the world's sector list */
  for (i = 0; i < the_world.xdim; ++i) {
    for (j = 0; j < the_world.ydim; ++j) {
      the_world.sect_list[i][j].x = i;
      the_world.sect_list[i][j].y = j;
/*       the_world.sect_list[i][j].altitude = random() % 7 - 3; */
/*       the_world.sect_list[i][j].altitude = (i + j) % 7 - 3; */
      the_world.sect_list[i][j].altitude = (sin(i*0.2 + j*0.02) + 1) * 3.5;
      if (i < 5 && j < 5) {
        the_world.sect_list[i][j].owner = 1;
      } else if (i < 10 && j < 5) {
        the_world.sect_list[i][j].owner = 2;
      } else {
        the_world.sect_list[i][j].owner = (i+j) % 4;
      }
    }
  }
  
  /* fill out the list of nations */
  the_world.nations[0].id = 0;
  strcpy(the_world.nations[0].name, "Gamemaster");
  the_world.nations[1].id = 1;
  strcpy(the_world.nations[1].name, "Obelix");
  the_world.nations[2].id = 2;
  strcpy(the_world.nations[2].name, "Ideefix");
  the_world.nations[3].id = 3;
  strcpy(the_world.nations[3].name, "Panoramix");
/*   world_print_nation(&the_world); */
/*   printf("\n\n"); */
  world_print_altitude(&the_world);
  world_write(&the_world, "dom_world");
  return 0;
}
