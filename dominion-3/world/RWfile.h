/* RWfile.h -- prototypes for Dominion file I/O */

#include <stdio.h>

#include "dom_world.h"

void terr_write_world(Sworld *wp, int file_format);
void write_sector(FILE *fp, Ssector sect, int file_format,
		  void (*Wint)(), void (*Wstring)());
void write_magic_ascii(FILE *fp);
void write_magic_binary(FILE *fp);
void write_int_ascii(FILE *fp, int x);
void write_int_binary(FILE *fp, int x);
void write_string_ascii(FILE *fp, char *s);
void write_string_binary(FILE *fp, char *s);

void terr_read_world(Sworld *wp);
void read_sector(FILE *fp, Ssector *sp, int file_format,
		 int (*Rint)(), void (*Rstring)());
int read_int_ascii(FILE *fp);
int read_int_binary(FILE *fp);
void read_string_ascii(FILE *fp, char **sp);
void read_string_binary(FILE *fp, char **sp);
