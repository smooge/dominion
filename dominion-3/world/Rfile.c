/* Rfile.c -- utility routines to read Dominion data files */

#include <stdio.h>
#include <stdlib.h>
#include <netinet/in.h>

#include "dom_world.h"
#include "RWfile.h"

void terr_read_world(Sworld *wp,   int *file_formatp)
{
  FILE *fp;
  int (*Rint)(FILE *fp);
  void (*Rstring)(FILE *fp, char **sp);
  char c0, c1;
  int i, j;

  if ((fp = fopen(TERR_FNAME, "r")) == NULL) {
    clean_exit(2);
  }

  if (((c0 = fgetc(fp)) == FORMAT_ASCII_0)
      && ((c1 = fgetc(fp)) == FORMAT_ASCII_1)) {
    *file_formatp = TERR_FORMAT_ASCII;
    Rint = read_int_ascii;
    Rstring = read_string_ascii;
  } else if ((c0 == FORMAT_BINARY_0) && (c1 == FORMAT_BINARY_1)) {
    *file_formatp = TERR_FORMAT_BINARY;
    Rint = read_int_binary;
    Rstring = read_string_binary;
  } else {
    fclose(fp);
    clean_exit(3);
    return;
  }

  /* for ascii, read in the newline */
  if (*file_formatp == TERR_FORMAT_ASCII) {
    (void) fgetc(fp);
  }

  Rstring(fp, &wp->name);
  wp->age = Rint(fp);
  wp->topology = Rint(fp);
  wp->xsize = Rint(fp);
  wp->ysize = Rint(fp);

  printf("World data: name %s, age %d, topology %d, size (%d, %d)\n",
	 wp->name, wp->age, wp->topology, wp->xsize, wp->ysize);

  wp->map = (Ssector **) malloc(wp->xsize*sizeof(Ssector *));
  for (i = 0; i < wp->xsize; ++i) {
    wp->map[i] = (Ssector *) malloc(wp->ysize*sizeof(Ssector));
  }

  for (i = 0; i < wp->xsize; ++i) {
    for (j = 0; j < wp->ysize; ++j) {
      read_sector(fp, &wp->map[i][j], *file_formatp, Rint, Rstring);
    }
  }

  fclose(fp);
}

/* reads in a single sector; note that attention is paid to the file
   format and to the name */
void read_sector(FILE *fp, Ssector *sp, int file_format,
		 int (*Rint)(FILE *fp), void (*Rstring)(FILE *fp, char **sp))
{
  sp->x = Rint(fp);
  sp->y = Rint(fp);
  sp->terrain = Rint(fp);
  sp->altitude = Rint(fp);
  sp->climate = Rint(fp);
  sp->designation = Rint(fp);
  sp->soil = Rint(fp);
  sp->metal = Rint(fp);
  sp->jewels = Rint(fp);
  sp->defense = Rint(fp);
  sp->roads = Rint(fp);
  sp->owner = Rint(fp);
  sp->name = (char *) Rint(fp);	/* FIXME: must make this Rptr() */
  if (sp->name) {
    Rstring(fp, &(sp->name));
  }
}

/* read in all nation structures */
int nat_read_all(Snation **nation_listp, int *file_formatp)
{
  FILE *fp;
  int n_nations;
  void *(*Rptr)(FILE *fp);
  int (*Rint)(FILE *fp);
  void (*Rstring)(FILE *fp, char **sp);
  void (*Rstring_fixed)(FILE *fp, char *s);
  char c0, c1;
  int i;
  Snation *np;
  struct pt_list *ptlist, *tmp_ptlist;

  if ((fp = fopen(NAT_FNAME, "r")) == NULL) {
    clean_exit(2);
  }

  if (((c0 = fgetc(fp)) == FORMAT_ASCII_0)
      && ((c1 = fgetc(fp)) == FORMAT_ASCII_1)) {
    *file_formatp = TERR_FORMAT_ASCII;
    Rint = read_int_ascii;
    Rptr = read_ptr_ascii;
    Rstring = read_string_ascii;
    Rstring_fixed = read_string_fixed_ascii;
  } else if ((c0 == FORMAT_BINARY_0) && (c1 == FORMAT_BINARY_1)) {
    *file_formatp = NAT_FORMAT_BINARY;
    Rint = read_int_binary;
    Rptr = read_ptr_binary;
    Rstring = read_string_binary;
    Rstring_fixed = read_string_fixed_binary;
  } else {
    fclose(fp);
    clean_exit(3);
    return -1;
  }

  /* for ascii, read in the newline */
  if (*file_formatp == TERR_FORMAT_ASCII) {
    (void) fgetc(fp);
  }

  np = (Snation *) malloc(sizeof(Snation));
  n_nations = 1;		/* at least one nation */
  *nation_listp = malloc(sizeof(Snation));
  for (i = 0; ; ++i) {
    long file_pos;
/*     np = &(nation_list[i]); */
    /* start with ugly kludge to see if there are any more nations */
    file_pos = ftell(fp);
    fseek(fp, 0, SEEK_END);
    if (file_pos == ftell(fp)) { /* are we at the end? */
      break;
    }
    fseek(fp, file_pos, SEEK_SET);

    /* if there is another nation in the file, read it in */
    np->id = Rint(fp);
    Rstring_fixed(fp, np->name);
    Rstring_fixed(fp, np->leader);
    Rstring_fixed(fp, np->passwd);
    np->capital.x = Rint(fp);
    np->capital.y = Rint(fp);
    np->ptlist = Rptr(fp);
    /* if the list is not NULL, make sure I allocate the first element
       before entering the loop, so I can hook the nation structure to
       the list, which is only singly linked */
    if (np->ptlist != NULL) {
      np->ptlist = (struct pt_list *) malloc(sizeof(struct pt_list));
      np->ptlist->pt.x = Rint(fp);
      np->ptlist->pt.y = Rint(fp);
      np->ptlist->next = Rptr(fp);
      tmp_ptlist = np->ptlist;
      /* ptlist = np->ptlist->next; */
      /* if np->ptlist was non-null, read it in, allocating space as
	 we go; FIXME: must examine this better: it's a kludge */
      while (tmp_ptlist->next) {
	ptlist = (struct pt_list *) malloc(sizeof(struct pt_list));
	tmp_ptlist->next = ptlist;
	tmp_ptlist = tmp_ptlist->next;
	ptlist->pt.x = Rint(fp);
	ptlist->pt.y = Rint(fp);
	ptlist->next = Rptr(fp);
      }
    }
    if (i > 0) {
      ++n_nations;
      *nation_listp = realloc(*nation_listp, n_nations*sizeof(Snation));
    }
/*     (*nation_listp)[i] = *np; */
    strcpy((*nation_listp)[i].name, np->name);
    strcpy((*nation_listp)[i].leader, np->leader);
    strcpy((*nation_listp)[i].passwd, np->passwd);
    (*nation_listp)[i].capital = np->capital;
    (*nation_listp)[i].ptlist = np->ptlist;
  }

  free(np);
/*   fclose(fp); */
  return n_nations;
}

int read_int_ascii(FILE *fp)
{
  int x;

  fscanf(fp, "%d\n", &x);
  return x;
}

int read_int_binary(FILE *fp)
{
  int x;

  fread(&x, sizeof(x), 1, fp);
  if (sizeof(x) == sizeof(long)) {
    return ntohl(x);
  } else if (sizeof(x) == sizeof(long)) {
    return ntohs(x);
  } else {
    clean_exit(4);
  }
}

void *read_ptr_ascii(FILE *fp)
{
  long x;

  fscanf(fp, "%ld\n", &x);
  return (void *) x;
}

void *read_ptr_binary(FILE *fp)
{
  void *x;

  fread(&x, sizeof(x), 1, fp);
  return (void *) x;
}

void read_string_ascii(FILE *fp, char **sp)
{
  char tmp_str[NAMELEN];	/* assume it will never be more than so long */
  fscanf(fp, "%s\n", tmp_str);
  *sp = (char *) malloc(strlen(tmp_str)+1);
  strcpy(*sp, tmp_str);
}

void read_string_binary(FILE *fp, char **sp)
{
}

/* these are strings of fixed length, which means we don't malloc them
   ourselves; we just stuff them. */
void read_string_fixed_ascii(FILE *fp, char *s)
{
  /*  char tmp_str[NAMELEN];*/	/* assume it will never be more than so long */
  fscanf(fp, "%s\n", s);
/*   *sp = (char *) malloc(strlen(tmp_str)+1); */
/*   strcpy(*sp, tmp_str); */
}

void read_string_fixed_binary(FILE *fp, char *s)
{
}
