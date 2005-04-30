#include <stdio.h>

#include "world.h"

void exe_start_common(FILE *fpr, FILE *fpw, char *args_str)
{
  if (args_str) {
    fprintf(fpw, "# dude, args are %s\n", args_str);
  } else {
    fprintf(fpw, "# dude, no args given\n");
  }
}

void exe_end_common(FILE *fpr, FILE *fpw, char *args_str)
{
  fflush(fpw);
}

void exe_get_nations_list(FILE *fpr, FILE *fpw, char *args_str)
{
  int i;
  extern World *worldp;
  exe_start_common(fpr, fpw, args_str);
  for (i = 0; i < worldp->n_nations; ++i) {
    printf("%d %s\n", i, worldp->nations[i].name);
    fprintf(fpw, "NATIONS_LIST: %d %s\n", i, worldp->nations[i].name);
  }
  exe_end_common(fpr, fpw, args_str);
}

void exe_get_nation_info(FILE *fpr, FILE *fpw, char *args_str)
{
  exe_start_common(fpr, fpw, args_str);
  exe_end_common(fpr, fpw, args_str);
}

void exe_get_sector_info(FILE *fpr, FILE *fpw, char *args_str)
{
  exe_start_common(fpr, fpw, args_str);
  exe_end_common(fpr, fpw, args_str);
}
