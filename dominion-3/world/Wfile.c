/* Wfile.c -- utility routines to write Dominion data files */

#include <stdio.h>
#include <netinet/in.h>

#include "dom_world.h"
#include "RWfile.h"

void terr_write_world(Sworld *wp, int file_format)
{
  FILE *fp;
  void (*Wint)(), (*Wstring)();
  int i, j;

  if ((fp = fopen(TERR_FNAME, "w")) == NULL) {
    clean_exit(2);
  }

  if (file_format == TERR_FORMAT_ASCII) {
    write_magic_ascii(fp);
    Wint = write_int_ascii;
    Wstring = write_string_ascii;
  } else {
    write_magic_binary(fp);
    Wint = write_int_binary;
    Wstring = write_string_binary;
  }

  Wstring(fp, wp->name);
  Wint(fp, wp->age);
  Wint(fp, wp->topology);
  Wint(fp, wp->xsize);
  Wint(fp, wp->ysize);

  for (i = 0; i < wp->xsize; ++i) {
    for (j = 0; j < wp->ysize; ++j) {
       write_sector(fp, wp->map[i][j], file_format, Wint, Wstring);
    }
  }

  fclose(fp);
}

void write_sector(FILE *fp, Ssector sect, int file_format,
		  void (*Wint)(), void (*Wstring)())
{
  Wint(fp, sect.x);
  Wint(fp, sect.y);
  Wint(fp, sect.terrain);
  Wint(fp, sect.altitude);
  Wint(fp, sect.climate);
  Wint(fp, sect.designation);
  Wint(fp, sect.soil);
  Wint(fp, sect.metal);
  Wint(fp, sect.jewels);
  Wint(fp, sect.defense);
  Wint(fp, sect.roads);
  Wint(fp, sect.owner);
  Wint(fp, (long) sect.name);	/* write out the pointer */
  if (sect.name != NULL) {
    /* if there actually is a name, write it out */
    Wstring(fp, sect.name);
  }
}

/* write the magic number to file */
void write_magic_ascii(FILE *fp)
{
  fprintf(fp, "%c%c\n", FORMAT_ASCII_0, FORMAT_ASCII_1);
}

void write_magic_binary(FILE *fp)
{
  /* the only difference is that I do not put the newline in there */
  fprintf(fp, "%c%c", FORMAT_BINARY_0, FORMAT_BINARY_1);
}

void write_int_ascii(FILE *fp, int x)
{
  fprintf(fp, "%d\n", x);
}

/* write out the integer to the already opened file; make sure it is
   written in network order */
void write_int_binary(FILE *fp, int x)
{
  if (sizeof(int) == sizeof(long)) {
    x = htonl(x);
  } else if (sizeof(int) == sizeof(short)) {
    x = htons(x);
  } else {			/* int is neither short nor long? */
    clean_exit(1);
  }
  fwrite((char *) (&x), sizeof(x), 1, fp);
}

void write_string_ascii(FILE *fp, char *s)
{
  fprintf(fp, "%s\n", s);
}

/* write out the integer to the already opened file; make sure it is
   written in network order */
void write_string_binary(FILE *fp, char *s)
{
/*   char tmp_str[NAME_LEN]; */
/*   strncpy(tmp_str, s, NAME_LEN); */
/*   fwrite(tmp_str, NAME_LEN, 1, fp); */
  fwrite(s, strlen(s)+1, 1, fp);
}
