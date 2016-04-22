/* world.c -- routines to load the world file and other files; for use
   by the server, since files are loaded directly from the database. */
#include <stdio.h>
#include <string.h>

#include "dom_world.h"

extern Snation *nation_list;
extern int n_nations;

/* returns 1 if the nation with the given name exists; 0 otherwise */
int nation_exists(char *name)
{
  int i;

  for (i = 0; i < n_nations; ++i) {
    if (strcmp(nation_list[i].name, name) == 0) {
      return 1;
    }
  }
  return 0;
}

/* returns 1 if the nation with the given name has the given password;
   0 otherwise */
int passwd_is_correct(char *name, char *passwd)
{
  int i;

  if (!nation_exists(name)) {
    return 0;
  }

  for (i = 0; i < n_nations; ++i) {
    if (strcmp(nation_list[i].passwd, passwd) == 0) {
      return 1;
    }
  }
  return 0;
}

/* returns a pointer to the nation structure with the given name;
   returns NULL if there is no such nation */
Snation *get_nation(char *name)
{
  int i;

  for (i = 0; i < n_nations; ++i) {
    if (strcmp(nation_list[i].name, name) == 0) {
      return &(nation_list[i]);
    }
  }
  return NULL;
}
