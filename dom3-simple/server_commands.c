#include <stdio.h>
#include <string.h>
#include <assert.h>

#include "world.h"

#define INPUT_STR_LEN 1000

World *get_world_ptr();
int get_current_nation_id();
void server_close_socket();

void exe_start_common(FILE *fpr, FILE *fpw, char *args_str)
{
  if (args_str) {
/*     fprintf(fpw, "# dude, args are %s\n", args_str); */
  } else {
/*     fprintf(fpw, "# dude, no args given\n"); */
  }
}

void exe_end_common(FILE *fpr, FILE *fpw, char *args_str)
{
  fflush(fpw);
}

void exe_get_nations_list(FILE *fpr, FILE *fpw, char *args_str)
{
  int i;
  World *worldp = get_world_ptr();
  exe_start_common(fpr, fpw, args_str);
  for (i = 0; i < worldp->n_nations; ++i) {
    printf("%d %s\n", i, worldp->nations[i].name);
    fprintf(fpw, "NATIONS_LIST: %d %s\n", i, worldp->nations[i].name);
  }
  exe_end_common(fpr, fpw, args_str);
}

void exe_get_nation_info(FILE *fpr, FILE *fpw, char *args_str)
{
  char first_arg[INPUT_STR_LEN];
  int nargs;
  int i;
  int nation_id;
  
  World *worldp = get_world_ptr();
  exe_start_common(fpr, fpw, args_str);
  nargs = sscanf(args_str, "%s", first_arg);
  printf("nargs is %d\n", nargs);
  if (nargs < 1) {
    return;
  }
  printf("first arg is <%s>\n",first_arg);
  
  for (i = 0; i < worldp->n_nations; ++i) {
    printf("%d %s\n", i, worldp->nations[i].name);
    if (strcmp(first_arg, worldp->nations[i].name) == 0) {
      printf("Dude, the nation %s is recognized\n", first_arg);
      nation_id = worldp->nations[i].id;
      break;
    }

  }
  fprintf(fpw, "NATION_INFO: %s %s\n", "NAME", worldp->nations[i].name);
  fprintf(fpw, "NATION_INFO: %s %d\n", "ID", worldp->nations[i].id);

  
  
  exe_end_common(fpr, fpw, args_str);
}

void exe_get_sector_info(FILE *fpr, FILE *fpw, char *args_str)
{
  int nargs;
  int x;
  int y;

  exe_start_common(fpr, fpw, args_str);
  nargs = sscanf(args_str,"%d%d" ,&x,&y);
  printf("nargs is %d\n", nargs);
  if (nargs != 2) {
    return;
  }
  printf("X=<%d>,Y=<%d>\n",x,y);
  exe_end_common(fpr, fpw, args_str);
}

void exe_get_world_size(FILE *fpr, FILE *fpw, char *args_str)
{
  World *worldp = get_world_ptr();
  exe_start_common(fpr, fpw, args_str);
  fprintf(fpw, "WORLD_SIZE: %d %d\n", worldp->xdim, worldp->ydim);
  exe_end_common(fpr, fpw, args_str);
}

void exe_get_point_list(FILE *fpr, FILE *fpw, char *args_str)
{
  World *worldp = get_world_ptr();
  char name[INPUT_STR_LEN];
  int i, nargs;
  int nid;
  exe_start_common(fpr, fpw, args_str);
  nargs = sscanf(args_str, "%s", name);
  assert(nargs == 1);
  nid = nation_name2id(worldp, name);
  assert(nid != -1);
  fprintf(fpw, "SECTOR_LIST_FOR_NATION: %s\n", name);
  for (i = 0; i < worldp->nations[nid].n_points; ++i) {
    Point p;
    p = point2rel_point(worldp, nid, worldp->nations[nid].point_list[i]);
    fprintf(fpw, "SECTOR: %d %d\n", p.x, p.y);
  }
  exe_end_common(fpr, fpw, args_str);
}

void exe_quit(FILE *fpr, FILE *fpw, char *args_str)
{
  exe_start_common(fpr, fpw, args_str);
  server_close_socket();
  exe_end_common(fpr, fpw, args_str);
}
