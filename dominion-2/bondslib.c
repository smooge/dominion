/* bonds.c -- routines that allow a nation to issue bonds */

/* Copyright (C) 1990-2016 Free Software Foundation, Inc.
   this file is part of dominion
   Please see top level file COPYRIGHT for copyright and license details. */

#include "dominion.h"		/* this includes bonds.h */
#include "misc.h"

extern Sworld world;

/* reads the bonds issued by that nation from a file at loading time */
void load_bonds(Snation *np)
{
  char bonds_fname[PATHLEN];
  FILE *fbonds;
  Sbonds /* *bondlist, */ tmp_bond;

  sprintf(bonds_fname, "%s/bonds.%d", BONDS_DIR, np->id);
  if ((fbonds = fopen(bonds_fname, "r")) == NULL) { /* no bonds */
    return;
  }
  while (fread(&tmp_bond, sizeof(Sbonds), 1, fbonds) == sizeof(Sbonds)) {
    
  }

  fclose(fbonds);
}
