/* RWfile.h -- prototypes for Dominion file I/O */

#include <stdio.h>

#include "dom_world.h"

/* terrain/world related routines */
void terr_write_world(Sworld *wp, int file_format);
void write_sector(FILE *fp, Ssector sect, int file_format,
		  void (*Wint)(), void (*Wstring)());

void terr_read_world(Sworld *wp, int *file_formatp);
void read_sector(FILE *fp, Ssector *sp, int file_format,
		 int (*Rint)(), void (*Rstring)());

/* nation related routines */
void nat_write_all(Snation *nation_list, int n_nations, int file_format);
int nat_read_all(Snation **nation_listp, int *file_formatp);

/* utility routines */
void write_magic_ascii(FILE *fp);
void write_magic_binary(FILE *fp);
void write_int_ascii(FILE *fp, int x);
void write_int_binary(FILE *fp, int x);
void write_string_ascii(FILE *fp, char *s);
void write_string_binary(FILE *fp, char *s);

int read_int_ascii(FILE *fp);
int read_int_binary(FILE *fp);
void *read_ptr_ascii(FILE *fp);
void *read_ptr_binary(FILE *fp);
void read_string_ascii(FILE *fp, char **sp);
void read_string_binary(FILE *fp, char **sp);
void read_string_fixed_ascii(FILE *fp, char *s);
void read_string_fixed_binary(FILE *fp, char *s);

/* error handling */
void clean_exit(int code);
