/* news.h - structures used in the News system */

/* Copyright (C) 1990-2016 Free Software Foundation, Inc.
   this file is part of dominion
   Please see top level file COPYRIGHT for copyright and license details. */

struct s_group {
  char name[NAMELEN];   /* The name of the group */
  int  first,last;     /* The numbers of the first and last article numbers */
  char postable;       /* A 'boolean'-Can the players post to the group? */
  struct s_group *next;
}; 
typedef struct s_group Sgroup;

struct s_article {
  int art_num;
  char date[NAMELEN];
  char sender[2*NAMELEN+4];	/* "leader of nation" */
  char subject[EXECLEN];
  int read;   /* Has the article been read? */
};
typedef struct s_article Sarticle;
