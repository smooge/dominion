#include <stdio.h>
#include <netinet/in.h>
#include <assert.h>
#include <stdlib.h>
#include <string.h>

#include "world.h"

/**
 * world_write:
 * @the_world: 
 * @filename: 
 * 
 * 
 **/
void world_write(World *worldp, char *filename)
{
  FILE *fp;
  int i, j;

  assert(fp = fopen(filename, "w"));
  /* write out the world dimensions */
  fprintf(fp, "WORLD_DIMENSIONS: %d %d\n",
          worldp->xdim, worldp->ydim);
  /* now write out the number of nations */
  fprintf(fp, "%d\n", worldp->n_nations);
  /* now write out the list of nations */
  fprintf(fp, "____START_NATION_LIST____\n");
  for (i = 0; i < worldp->n_nations; ++i) {
    int s;
    /* temp variable for this nation */
    Nation *np = &worldp->nations[i];
    fprintf(fp, "%d %s\n", np->id, np->name);
    fprintf(fp, "______START_NATION_INFO______\n");
    fprintf(fp, "CAPITAL: %d %d\n", np->capital.x, np->capital.y);
    fprintf(fp, "N_POINTS: %d\n", np->n_points);
    for (s = 0; s < np->n_points; ++s) {
      fprintf(fp, "SECT:     %d %d\n",
              np->point_list[s].x, np->point_list[s].y);
    }
    fprintf(fp, "______END_NATION_INFO______\n");
  }
  fprintf(fp, "____END_NATION_LIST____\n");
  /* now write out each sector's info */
  fprintf(fp, "____START_SECTOR_LIST____\n");
  for (i = 0; i < worldp->xdim; ++i) {
    for (j = 0; j < worldp->ydim; ++j) {
      Sector sect = worldp->sect_list[i][j];
      fprintf(fp, "%d %d %d %d %d\n", sect.x, sect.y,
              sect.altitude, sect.owner, sect.pop );
    }
  }
  fprintf(fp, "____END_SECTOR_LIST____\n");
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
  int nid, i, j;

  assert(fp = fopen(filename, "r"));
  /* read in the world dimensions */
  fscanf(fp, "WORLD_DIMENSIONS: %d %d\n", &worldp->xdim, &worldp->ydim);
  /* now read in the number of nations */
  fscanf(fp, "%d\n", &worldp->n_nations);
  /* now read in the list of nations */
  fscanf(fp, "____START_NATION_LIST____\n");
  for (nid = 0; nid < worldp->n_nations; ++nid) {
    int s;
    Nation *np = &worldp->nations[nid];
    fscanf(fp, "%d %s\n", &np->id, np->name);
    fscanf(fp, "______START_NATION_INFO______\n");
    /* read in capital location and how many sectors that nation
       owns */
    fscanf(fp, "CAPITAL: %d %d\n", &np->capital.x, &np->capital.y);
    fscanf(fp, "N_POINTS: %d\n", &np->n_points);
    if (np->n_points > 0) {
      np->point_list = (Point *) malloc(np->n_points*sizeof(Point));
    }
    for (s = 0; s < np->n_points; ++s) {
      fscanf(fp, "SECT:    %d %d\n",
             &np->point_list[s].x, &np->point_list[s].y);
    }
    fscanf(fp, "______END_NATION_INFO______\n");
  }
  fscanf(fp, "____END_NATION_LIST____\n");

  /* now read in each sector's info */
  fscanf(fp, "____START_SECTOR_LIST____\n");
  for (i = 0; i < worldp->xdim; ++i) {
    for (j = 0; j < worldp->ydim; ++j) {
      Sector sect;
/*       Sector sect = worldp->sect_list[i][j]; */
      fscanf(fp, "%d %d %d %d %d\n", &sect.x, &sect.y,
              &sect.altitude, &sect.owner, &sect.pop);
      worldp->sect_list[i][j] = sect;
    }
  }
  fscanf(fp, "____END_SECTOR_LIST____\n");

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
      /* for now just use the first letter of the nation name */
      char mark = worldp->nations[nation_id].name[0];
      if (nation_id == 0) {     /* for 0 use '-' */
        mark = '-';
      }
      printf("%c ", mark);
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
      /* add 3 to the altitude so that we print single digits and it
         looks OK as an ASCII map */
      printf("%d ", worldp->sect_list[i][j].altitude + 3);
    }
    printf("\n");
  }
}

/**
 * nation_name2id:
 * @worldp: 
 * @nation_name: 
 * 
 * 
 * 
 * Return value: the nation id if found, -1 otherwise
 **/
int nation_name2id(World *worldp, char *nation_name)
{
  int i;

  for (i = 0; i < worldp->n_nations; ++i) {
/*     printf("%d %s\n", i, worldp->nations[i].name); */
    if (strncmp(nation_name, worldp->nations[i].name,
                strlen(nation_name)) == 0) {
/*       printf("Dude, the nation %s is recognized\n", nation_name); */
      return worldp->nations[i].id;
    }
  }
  return -1;
}

/**
 * point_renorm:
 * @xp: 
 * @yp: 
 * 
 * 
 **/
void point_renorm(World *worldp, int *xp, int *yp)
{
  *xp = (*xp + worldp->xdim) % worldp->xdim;
  *yp = (*yp + worldp->ydim) % worldp->ydim;
  assert(*xp >= 0 && *yp >= 0);
}

/**
 * point2rel_point:
 * @worldp: 
 * @nation_id: 
 * @p: 
 * 
 * 
 * 
 * Return value: 
 **/
Point point2rel_point(World *worldp, int nation_id, Point p)
{
  Point capital;
  Point rel_point;
  assert(nation_id >= 0 && nation_id < worldp->n_nations);
  capital = worldp->nations[nation_id].capital;
  rel_point.x = p.x - capital.x;
  rel_point.y = p.y - capital.y;
  /* NOTE: for relative coordinates we don't renormalize */
  return rel_point;
}

Point rel_point2point(World *worldp, int nation_id, Point rel_point)
{
  Point capital;
  Point abs_point;
  assert(nation_id >= 0 && nation_id < worldp->n_nations);
  capital = worldp->nations[nation_id].capital;
  abs_point.x = rel_point.x + capital.x;
  abs_point.y = rel_point.y + capital.y;
  point_renorm(worldp, &abs_point.x, &abs_point.y);
  return abs_point;
}
