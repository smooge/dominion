#include <stdio.h>
#include <string.h>
#include <math.h>
#include <stdlib.h>

#include "world.h"

int main(int argc, char *argv[])
{
  int nid, i, j;
  int alt;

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
      alt = (sin(i*0.2 + j*0.02) + 1) * 3.5;
      the_world.sect_list[i][j].altitude = alt;
      /*
      if (alt < 0) {
	strcpy(lt_str, "water");
      }

	else if(alt == 1, lt_str == marsh)
	else if(alt == 1, lt_str == marsh)
	else if(alt == 1, lt_str == marsh)
     strcpy(the_world.sect_list[i][j].l_type, lt_str); 
      */

/*       if (i < 5 && j < 5) { */
/*         the_world.sect_list[i][j].owner = 1; */
/*       } else if (i < 10 && j < 5) { */
/*         the_world.sect_list[i][j].owner = 2; */
/*       } else { */
/*         the_world.sect_list[i][j].owner = (i+j) % 4; */
/*       } */
      the_world.sect_list[i][j].pop = 10; /*POPULATION CONTROL if only it was that easy*/
      the_world.sect_list[i][j].owner = 0; /* at first no owner */
    }
  }
  
  /* fill out the list of nations */
  /* first set up their capitals */
  nid = 0;
  the_world.nations[nid].n_points = 0;
  strcpy(the_world.nations[nid].name, "Gamemaster");
  the_world.nations[nid].capital.x = 8*(nid + nid/2);
  the_world.nations[nid].capital.y = 8*(nid + (nid/2)*(nid+1)%2);

  nid = 1;
  strcpy(the_world.nations[nid].name, "Obelix");
  the_world.nations[nid].capital.x = 8*(nid + nid/2);
  the_world.nations[nid].capital.y = 8*(nid + (nid/2)*(nid+1)%2);
  
  nid = 2;
  strcpy(the_world.nations[nid].name, "Ideefix");
  the_world.nations[nid].capital.x = 8*(nid + nid/2);
  the_world.nations[nid].capital.y = 8*(nid + (nid/2)*(nid+1)%2);

  nid = 3;
  strcpy(the_world.nations[nid].name, "Panoramix");
  the_world.nations[nid].capital.x = 8*(nid + nid/2);
  the_world.nations[nid].capital.y = 8*(nid + (nid/2)*(nid+1)%2);

  /* now give them 8 sectors around their capitals */
  for (nid = 1; nid < the_world.n_nations; ++nid) {
    /* initialize each nation with a basic set of 9 sectors */
    Nation *np = &the_world.nations[nid];
    np->n_points = 0;
    np->id = nid;
    /* clever trick to find where the capital goes */
    np->capital.x = 8*(nid + nid/2);
    np->capital.y = 8*(nid + (nid/2)*(nid+1)%2);
    np->point_list = malloc(1*sizeof(Point));
    np->point_list[np->n_points].x = np->capital.x;
    np->point_list[np->n_points].y = np->capital.y;
    np->n_points = 1;
    for (i = 0; i < 3; ++i) {
      for (j = 0; j < 3; ++j) {
        int abs_x = np->capital.x - 1 + i;
        int abs_y = np->capital.y - 1 + j;
        point_renorm(&the_world, &abs_x, &abs_y);
        /* set ownership of the sector */
        the_world.sect_list[abs_x][abs_y].owner = nid;
        if (i != 1 || j != 1) { /* don't re-add the capital */
          /* add to the list of sectors owned by that nation */
          np->point_list = realloc(np->point_list,
                                   (1+np->n_points)*sizeof(Point));
          np->point_list[np->n_points].x = abs_x;
          np->point_list[np->n_points].y = abs_y;
          ++np->n_points;
        }
      }
    }
  }

  world_print_nation(&the_world);
  printf("\n\n");
  world_print_altitude(&the_world);
  world_write(&the_world, "dom_world");
  return 0;
}
