#include <stdio.h>
#include <netinet/in.h>

#include "dom_world.h"

Sworld world;
static int file_format = TERR_FORMAT_ASCII;

void terr_write_world(Sworld *wp);
void write_magic_ascii(FILE *fp);
void write_magic_binary(FILE *fp);
void write_int_ascii(FILE *fp, int x);
void write_int_binary(FILE *fp, int x);

int main(int argc, char *argv[])
{
  int i;

  world.topology = TERR_TOPOLOGY_TORUS;
  world.xsize = 100;
  world.ysize = 100;
  world.sectors = (Ssector **) malloc(world.xsize*sizeof(Ssector *));
  for (i = 0; i < world.xsize; ++i) {
    world.sectors[i] = (Ssector *) malloc(world.ysize*sizeof(Ssector));
  }

  terr_write_world(&world);

  return 0;
}

void terr_write_world(Sworld *wp)
{
  FILE *fp;
  void (*Wint_func)(), (*Wstring_func)();

  fp = fopen(TERR_FNAME, "w");

  if (file_format == TERR_FORMAT_ASCII) {
    write_magic_ascii(fp);
    Wint_func = write_int_ascii;
  } else {
    write_magic_binary(fp);
    Wint_func = write_int_binary;
  }

  fclose(fp);
}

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
  fprintf(fp, "%d\n");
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
