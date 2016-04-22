/* dom_world.h -- general include file for dominion world data files */

#ifndef _DOM_WORLD_H___
#define _DOM_WORLD_H___

/*
 * Copyright (C) 1990 Free Software Foundation, Inc.
 * Written by the dominion project.
 *
 * This file is part of dominion.
 *
 * dominion is free software; you can redistribute it and/or
 * modify it under the terms of the GNU General Public License as published
 * by the Free Software Foundation; either version 1, or (at your option)
 * any later version.
 *
 * This software is distributed in the hope that it will be useful,
 * but WITHOUT ANY WARRANTY; without even the implied warranty of
 * MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
 * GNU General Public License for more details.
 *
 * You should have received a copy of the GNU General Public License
 * along with this software; see the file COPYING.  If not, write to
 * the Free Software Foundation, 675 Mass Ave, Cambridge, MA 02139, USA.
 */

#include "base.h"

/* terrain-related constants */
#define TERR_FNAME "terrain"

#define TERR_FORMAT_ASCII 0
#define TERR_FORMAT_BINARY 1

#define TERR_TOPOLOGY_TORUS 0

/* nation-related constants */
#define NAT_FNAME "nations"

#define NAT_FORMAT_ASCII 0
#define NAT_FORMAT_BINARY 1

struct pt {
  int x, y;
};
typedef struct pt Pt;

struct pt_list {
  Pt pt;
  struct pt_list *next;
};

struct s_sector {
  int x, y;
  short int terrain, altitude, climate, designation, soil, metal, jewels;
  short int defense;
  short int roads;
  short int owner;
  int n_people;
  long flags;
  char *name;
};
typedef struct s_sector Ssector;


struct s_nation {
  int id;
  char name[NAMELEN];
  char leader[NAMELEN];
  char passwd[NAMELEN];
  Pt capital;
  struct pt_list  *ptlist;
};
typedef struct s_nation Snation;


struct s_world {
  char *name;
  int age;			/* measured in thons */
  int topology;
  int xsize, ysize;
  Ssector **map;
};
typedef struct s_world Sworld;

/* an API for world and nation-related information */
int nation_exists(char *name);
int passwd_is_correct(char *name, char *passwd);
Snation *get_nation(char *name);

#endif /* _WORLD_H___ */
