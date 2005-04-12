#include <stdio.h>
#include <netinet/in.h>
#include <assert.h>
#include <stdlib.h>

#include "world.h"

/**
 * world_write:
 * @the_world: 
 * @filename: 
 * 
 * 
 **/
void world_write(World *the_world, char *filename)
{
  FILE *fp;
  int i, j;

  assert(fp = fopen(filename, "w"));
  /* write out the world dimensions */
  fprintf(fp, "%d %d\n", the_world->xdim, the_world->ydim);
  /* now write out each sector's info */
  fprintf(fp, "____START_SECTOR_LIST____\n");
  for (i = 0; i < the_world->xdim; ++i) {
    for (j = 0; j < the_world->ydim; ++j) {
      Sector sect = the_world->sect_list[i][j];
      fprintf(fp, "%d %d %d %d\n", sect.x, sect.y,
              sect.altitude, sect.owner);
    }
  }
  fprintf(fp, "____END_SECTOR_LIST____\n");
  /* now write out the number of nations */
  fprintf(fp, "%d\n", the_world->n_nations);
  /* now write out the list of nations */
  fprintf(fp, "____START_NATION_LIST____\n");
  for (i = 0; i < the_world->n_nations; ++i) {
    fprintf(fp, "%d %s\n",
            the_world->nations[i].id, the_world->nations[i].name);
  }
  fprintf(fp, "____END_NATION_LIST____\n");
}


/**
 * world_read:
 * @filename: 
 * 
 * note: allocates space for the world object
 * 
 * Return value: a pointer to a freshly allocated world object
 **/
World *world_read(char *filename)
{
  World *worldp;
  FILE *fp;
  worldp = (World *) malloc(sizeof(*worldp));
  int i, j;

  assert(fp = fopen(filename, "r"));
  /* read in the world dimensions */
  fscanf(fp, "%d %d\n", &worldp->xdim, &worldp->ydim);
  /* now write out each sector's info */
  fscanf(fp, "____START_SECTOR_LIST____\n");
  for (i = 0; i < worldp->xdim; ++i) {
    for (j = 0; j < worldp->ydim; ++j) {
      Sector sect;
/*       Sector sect = worldp->sect_list[i][j]; */
      fscanf(fp, "%d %d %d %d\n", &sect.x, &sect.y,
              &sect.altitude, &sect.owner);
      worldp->sect_list[i][j] = sect;
    }
  }
  fscanf(fp, "____END_SECTOR_LIST____\n");
  /* now write out the number of nations */
  fscanf(fp, "%d\n", &worldp->n_nations);
  /* now write out the list of nations */
  fscanf(fp, "____START_NATION_LIST____\n");
  for (i = 0; i < worldp->n_nations; ++i) {
    fscanf(fp, "%d %s\n",
           &worldp->nations[i].id, worldp->nations[i].name);
  }
  fscanf(fp, "____END_NATION_LIST____\n");

  return worldp;
}



/**
 * world_print_nation:
 * @worldp: 
 * 
 * 
 **/
void world_print_nation(World *worldp)
{
  int i, j;
  for (i = 0; i < worldp->xdim; ++i) {
    for (j = 0; j < worldp->ydim; ++j) {
      int nation_id = worldp->sect_list[i][j].owner;
      printf("%c ", worldp->nations[nation_id].name[0]);
    }
    printf("\n");
  }
}

/**
 * world_print_altitude:
 * @worldp: 
 * 
 * 
 **/
void world_print_altitude(World *worldp)
{
  int i, j;
  for (i = 0; i < worldp->xdim; ++i) {
    for (j = 0; j < worldp->ydim; ++j) {
/*       int nation_id = worldp->sect_list[i][j].owner; */
      printf("%d ", worldp->sect_list[i][j].altitude + 3);
    }
    printf("\n");
  }
}
