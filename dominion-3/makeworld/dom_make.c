#include "world.h"

Sworld world;

int main(int argc, char *argv[])
{
  int i;

  world.topology = TERR_TOPOLOGY_TORUS;
  world.xsize = 100;
  world.ysize = 100;
  Ssector **sectors = (Ssector **) malloc(world.xsize*sizeof(Ssector *));
  for (i = 0; i < world.xsize; ++i) {
    world.sectors[i] = (Ssector *) malloc(world.ysize*sezeof(Ssector));
  }

  return 0;
}
