/* Rfile.c -- utility routines to read Dominion data files */

#include <stdio.h>
#include <netinet/in.h>

#include "dom_world.h"
#include "RWfile.h"

void terr_read_world(Sworld *wp)
{
  FILE *fp;
  int (*Rint)();
  void (*Rstring)();
  char c0, c1;
  int i, j;
  int file_format;

  if ((fp = fopen(TERR_FNAME, "r")) == NULL) {
    clean_exit(2);
  }

  if (((c0 = fgetc(fp)) == FORMAT_ASCII_0)
      && ((c1 = fgetc(fp)) == FORMAT_ASCII_1)) {
    file_format = TERR_FORMAT_ASCII;
    Rint = read_int_ascii;
    Rstring = read_string_ascii;
  } else if ((c0 == FORMAT_BINARY_0) && (c1 == FORMAT_BINARY_1)) {
    file_format = TERR_FORMAT_BINARY;
    Rint = read_int_binary;
    Rstring = read_string_binary;
  } else {
    clean_exit(3);
  }

  /* for ascii, read in the newline */
  if (file_format == TERR_FORMAT_ASCII) {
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
      read_sector(fp, &wp->map[i][j], file_format, Rint, Rstring);
    }
  }

  fclose(fp);
}

/* reads in a single sector; note that attention is paid to the file
   format and to the name */
void read_sector(FILE *fp, Ssector *sp, int file_format,
		 int (*Rint)(), void (*Rstring)())
{
  sp->x = Rint(fp);
  sp->y = Rint(fp);
  sp->terrain = Rint(fp);
  sp->altitude = Rint(fp);
  sp->climate = Rint(fp);
  sp->designation = Rint(fp);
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

void read_string_ascii(FILE *fp, char **sp)
{
  char tmp_str[NAME_LEN];	/* assume it will never be more than so long */
  fscanf(fp, "%s\n", tmp_str);
  *sp = (char *) malloc(strlen(tmp_str)+1);
  strcpy(*sp, tmp_str);
}

void read_string_binary(FILE *fp, char **sp)
{
}
