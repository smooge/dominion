#include <stdio.h>
#include <stdlib.h>

#include <opt.h>

#include "dom_world.h"
#include "RWfile.h"

void parse_options(int argc, char *argv[]);

/* Sworld world; */
Snation *nation_list;
static int nat_file_format = NAT_FORMAT_ASCII;

char name[NAMELEN], leader[NAMELEN], passwd[NAMELEN];

int main(int argc, char *argv[])
{
  int i, j;
  int n_nations;

  parse_options(argc, argv);

  n_nations = nat_read_all(&nation_list, &nat_file_format);

  nat_write_all(nation_list, 1, nat_file_format);

  return 0;
}

/* parse_options() -- use James Theiler's opt package to parse long
   and short options */
void parse_options(int argc, char *argv[])
{
  optregister(name, CSTRING, 'n', "Name");
  opt_alias('n', "name");

  optregister(leader, CSTRING, 'l', "Leader");
  opt_alias('l', "leader");

  optregister(passwd, CSTRING, 'p', "Passwd");
  opt_alias('p', "passwd");
  getopts(argc, argv);
}
