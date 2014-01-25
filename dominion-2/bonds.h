 /* bonds.h -- data structures for the system of bonds */

#ifndef _BONDS_H
#define _BONDS_H

/* Copyright (C) 1990-2014 Free Software Foundation, Inc.
   this file is part of dominion
   Please see top level file COPYRIGHT for copyright and license details. */

#define BOND_VALUES 1000	/* 1 bond == 1000 sk. */

struct s_bonds {
  /* the number of bonds in this issue (in 1000 sk. units) */
  int amount;
  int mature_thon;		/* the thon this issue matures */
  struct s_bonds *next;		/* next in the list of what you've issued */
};

typedef struct s_bonds Sbonds;

#endif /* _BONDS_H */
