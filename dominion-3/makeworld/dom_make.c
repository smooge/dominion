#include <stdio.h>

#include "dom_world.h"
#include "RWfile.h"

Sworld world;
static int file_format = TERR_FORMAT_ASCII;
/* static int file_format = TERR_FORMAT_BINARY; */

int main(int argc, char *argv[])
{
  int i, j;

/*   world.name = "Middle_earth"; */
  world.name = (char *) malloc(strlen("Middle_Earth") + 1);
  strcpy(world.name, "Middle_Earth");
  world.age = 0;
  world.topology = TERR_TOPOLOGY_TORUS;
  world.xsize = 100;
  world.ysize = 120;
  world.map = (Ssector **) malloc(world.xsize*sizeof(Ssector *));
  for (i = 0; i < world.xsize; ++i) {
    world.map[i] = (Ssector *) malloc(world.ysize*sizeof(Ssector));
  }

  for (i = 0; i < world.xsize; ++i) {
    for (j = 0; j < world.ysize; ++j) {
      world.map[i][j].x = i;
      world.map[i][j].y = j;
      world.map[i][j].altitude = 1;
      world.map[i][j].n_people = 0;
      world.map[i][j].flags = 0;
      world.map[i][j].name = NULL;
    }
  }

  terr_write_world(&world, file_format);

  return 0;
}
