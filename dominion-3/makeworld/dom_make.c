#include <stdio.h>
#include <stdlib.h>

#include "dom_world.h"
#include "RWfile.h"

Sworld world;
Snation *nation_list;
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

  /* initialize a dummy nation and write it out; in the future this
     should not be in the makeworld program */
  nation_list = (Snation *) malloc(1*sizeof(Snation));
  nation_list[0].id = 0;
  strcpy(nation_list[0].name, "dummy_nation");
  strcpy(nation_list[0].leader, "dummy_leader");
  strcpy(nation_list[0].passwd, "dummy_passwd");
  nation_list[0].capital.x = 12;
  nation_list[0].capital.y = 42;
  nation_list[0].ptlist = (struct pt_list *) malloc(sizeof(struct pt_list));
  nation_list[0].ptlist->next
    = (struct pt_list *) malloc(sizeof(struct pt_list));
  nation_list[0].ptlist->pt.x = 12;
  nation_list[0].ptlist->pt.y = 42;

  nation_list[0].ptlist->next->pt.x = 12;
  nation_list[0].ptlist->next->pt.y = 43;
  nation_list[0].ptlist->next->next
    = (struct pt_list *) malloc(sizeof(struct pt_list));

  nation_list[0].ptlist->next->next->pt.x = 13;
  nation_list[0].ptlist->next->next->pt.y = 44;
  nation_list[0].ptlist->next->next->next = NULL;

  nat_write_all(nation_list, 1, file_format);

  return 0;
}
