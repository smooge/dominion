/* world.c -- routines to load the world file and other files; for use
   by the server, since files are loaded directly from the database. */
#include <stdio.h>
#include <string.h>

#include "dom_world.h"

extern Snation *nation_list;
extern int n_nations;

int nation_exists(char *nation)
{
  int i;

  for (i = 0; i < n_nations; ++i) {
    if (strcmp(nation_list[i].name, nation) == 0) {
      return 1;
    }
  }
  return 0;
}

int passwd_is_correct(char *nation, char *passwd)
{
  int i;

  if (!nation_exists(nation)) {
    return 0;
  }

  for (i = 0; i < n_nations; ++i) {
    if (strcmp(nation_list[i].passwd, passwd) == 0) {
      return 1;
    }
  }
  return 0;
}
