/* world.c -- routines to load the world file and other files; for use
   by the server, since files are loaded directly from the database. */
#include <stdio.h>
#include <string.h>

#include "dom_world.h"
#define IN_FILE_C
#include "costs.h"
#undef IN_FILE_C
#include "proto.h"

/* void init_wrap(); */
/* int check_compressed_world(char fname[]); */
/* void read_sector(FILE *fp, Ssector *sp); */
/* void read_geo(FILE *fp, Sgeo *geo); */
/* void read_nation(Snation *np, FILE *fp, Sworld *wp); */
/* void load_options(Snation *np); */
int extract_int_opt(char *string);
double extract_double_opt(char *string);
void convert_const_to_host(Sconstruction *to, Sconstruction *from);

Sworld world;
int (*wrapx)(), (*wrapy)();
int compressed_world = 0;
extern int debug;

void read_world(Sworld *wp, char fname[])
{
  int i, j;
  FILE *fp, *fopen();
  char cmd[200];

/*   load_world_options(); */
  compressed_world = check_compressed_world(fname);
  if (compressed_world) {
    sprintf(cmd, "zcat %s", fname);
    if ((fp = popen(cmd, "r")) == NULL) {
      printf("\r\ncannot open pipe <%s> for reading\r\n", cmd);
      clean_exit(1);
      exit(1);
    }
  } else {
    if ((fp = fopen(fname, "r")) == NULL) {
      printf("\r\ncannot open file <%s> for reading\r\n", fname);
      clean_exit();
      exit(1);
    }
  }
  printf("Reading world data file '%s'", fname);

  read_int( fp, &wp->turn); /* get current turn */
  read_int( fp, &wp->xmax);	/* get world size */
  read_int( fp, &wp->ymax);
  if (debug >= 3) {
    printf("File position is %ld\n",ftell(fp));
  }
  if (debug >= 1) {
    fprintf(stderr, "World size is %dx%d\n", wp->xmax, wp->ymax);
  }

  /* make space for world sectors */
  wp->map = (Ssector **) malloc(wp->xmax*sizeof(Ssector *));
  for (i =  0; i < wp->xmax; ++i) {
    wp->map[i] = (Ssector *) malloc(wp->ymax * sizeof(Ssector));
  }
  /* now read in the world map */
  for (i = 0; i < wp->xmax; ++i) {
    for (j = 0; j < wp->ymax; ++j) {
      if (debug >= 3) {		/* warning! lots of output! */
	printf("File position is %ld\n", ftell(fp));
      }

      read_sector(fp, &wp->map[i][j]);
      wp->map[i][j].alist = NULL;
    }
    if (i % (wp->xmax/8) == 0) {
      printf(".");
      fflush(stdout);
    }
/*     if (slow_flag && ((4*i) % wp->xmax < 4)) { */
/*       printf("[p]"); */
/*       fflush(stdout); */
/*       sleep(1);		*/ /*	slow it down a little */
/*     } */
  }
  if (debug >= 3) {
    printf("File position is %ld\n", ftell(fp));
  }

  /* load geography */
  read_geo(fp, &wp->geo);
  printf(".");
  fflush(stdout);

  /* now read in nations */
  read_int( fp, &wp->n_nations);
  fprintf(stderr, "\nReading in %d nations", wp->n_nations);
  fflush(stderr);
  wp->nations = (Snation *) malloc(wp->n_nations*sizeof(Snation));
  for (i = 0; i < wp->n_nations; ++i) {
    /* must find a better way of loading linked lists
       (when I make the nations be a linked list!!)
       */
    read_nation(&wp->nations[i], fp, wp);
    load_options(&wp->nations[i]);
#ifdef BONDS
    load_bonds(&wp->nations[i]);
#endif /* BONDS */
/*     if (slow_flag && ((4*i) % wp->n_nations < 4)) { */
/*       printf("[p]"); */
/*       fflush(stdout); */
/*       sleep(1);	 */		/* slow it down a little */
/*     } */

    fprintf(stderr, ".");
    fflush(stdout);
  }
  if (compressed_world) {
    pclose(fp);
  } else {
    fclose(fp);
  }
  init_wrap();
  printf("\n");
}


/* Wrapping functions are the heart and soul of the world's shape.
   These main functions, wrapx and wrapy, choose the proper function
   for the proper shape of the world in question. */
/* wrap(pp) - wraps a point to its proper location                        */
void wrap(Pt *pp)
{
  pp->x = (*wrapx)(pp->x,pp->y);
  pp->y = (*wrapy)(pp->x,pp->y);
}

/* Wrap functions for a TORUS world */

/* produce new value of x, if x is too big or negative */
int torus_wrapx(int x, int y)
{
  if (x >= world.xmax) {
    return x % world.xmax;
  }
  while (x < 0) {
    x += world.xmax;
  }
  return x;
}

int torus_wrapy(int x, int y)
{
  if (y >= world.ymax) {
    return y % world.ymax;
  }
  while (y < 0) {
    y += world.ymax;
  }
  return y;
}

void init_wrap() 
{
  int torus_wrapx(), torus_wrapy();
  switch(world.geo.topology) {
  case TORUS:
    wrapx = torus_wrapx;
    wrapy = torus_wrapy;
    break;
  default:
    printf("What world is this???\n");
    wrapx = torus_wrapx;
    wrapy = torus_wrapy;
    break;
  }
}

/* gets nation data for nation 'id', put it into '*np' takes in an
   integer nation id, and a pointer to a nation structure.  */
void load_nation(int id, Snation *np)
{
  FILE *exec_file;
  struct argument args[N_EXEC_ARGS];
  char filename[NAMELEN];
  int argc;
/*   extern Suser user; */

  *np = world.nations[id];
  /*  user.np = np; */	/* hmm.. must cleanup use of "Suser" in update */
    /* remember what the initial values were, before reading the exec file */
/*   user.init_money = user.np->money; */
/*   user.init_metal = user.np->metal; */
/*   user.init_jewels = user.np->jewels; */
/*   user.init_food = user.np->food; */
/*   user.id = np->id; */
  load_options(np);
  load_params(np);	/* Load the comp nation params.  KAH 6/9/93 */

  sprintf(filename, "exec/exec%d", np->id);
  exec_file = fopen(filename, "r");
  if (!exec_file && np->cn_flag == 0) {
    fprintf(stderr,
       "Nation %d (%s) has not yet played this turn.\n", np->id, np->name);
  } else {
#if 0
    /* FIXME: don't have execs yet */
    while ((argc = getexec(exec_file, args)) != -1) {
      run_exec_line(np, args);
    }
    if (exec_file != NULL) { fclose(exec_file); }
#endif /* 0 */
  }
}

/* this routine checks to see if the world file is in a compressed
   format.  It it is, it returns 1.  Otherwise, 0.  */
int check_compressed_world(char fname[])
{
  char Zname[200];
  FILE *fopen(),*fp;

  strcpy(Zname, fname);
  strcat(Zname, ".Z");		/* if .Z file exists, it must be compressed! */
  if ((fp = fopen(Zname, "r")) != NULL) {
    fclose(fp);
    return 1;
  }
  return 0;
}

/* This reads an int from a file in a network independant fashion */
int read_int(FILE *fp, int *valp)
{
  long long_val;
  int ret_value;

  ret_value = fread(&long_val, sizeof(long_val), 1, fp);
  *valp = (int) ntohl(long_val);
  return ret_value;
}


/* This loads global options into the global variables to be used in
   various places.  This allows for different bubble constructions
   costs for example. We case on the fist character, and then us
   strcmp to find out which particular option we're looking for.  New
   options should be added under the appropriate case, or a case
   should be made for them.  */
void load_world_options()
{
  char opt_line[200];
  FILE *fopt;
  int did = 0;

  if (debug >= 1) {
    printf("Checking for world options in %s: ", WORLD_OPTIONS);
  }
  if ((fopt = fopen(WORLD_OPTIONS,"r")) == NULL) {
    if (debug >= 1) { printf("not found\n"); }
    return;
  }
  if (debug >= 1) { printf("found!\n"); }
  while (fgets(opt_line, 199, fopt)) {
    switch (opt_line[0]) {
      case 'A': {
        if (is_option(opt_line, "ARMY_SIGHT")) {
          ARMY_SIGHT = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "ARMY_OVERHEAD")) {
          ARMY_OVERHEAD = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'B': {
        if (is_option(opt_line, "BUBBLE_COST_METAL")) {
          BUBBLE_COST_METAL = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "BUBBLE_COST")) {
          BUBBLE_COST = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "BATTLE_INTENSITY")) {
          BATTLE_INTENSITY = extract_double_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'C': {
        if (is_option(opt_line, "CARAVAN_CAPACITY")) {
          CARAVAN_CAPACITY = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'D': {
        if (is_option(opt_line, "DISBAND_RETURN")) {
          DISBAND_RETURN = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "DESTROY_METAL_REC")) {
          DESTROY_METAL_REC = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "DESTROY_MONEY_COST")) {
          DESTROY_MONEY_COST = extract_double_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'E': {
        if (is_option(opt_line, "EAT")) {
          EAT = extract_double_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'F': {
        if (is_option(opt_line, "FORT_COST_MONEY")) {
          FORT_COST_MONEY = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "FORT_COST_METAL")) {
          FORT_COST_METAL = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "FORT_BONUS_INCREASE")) {
          FORT_BONUS_INCREASE = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "FOOD_WEIGHT")) {
          FOOD_WEIGHT = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "FOOD_PROD")) {
          FOOD_PROD = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'G': {
	if (is_option(opt_line, "GEOGRAPHY_BONUS")) {
          GEOGRAPHY_BONUS = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'H': {
        if (is_option(opt_line, "HOSPITAL_MAINT_COST")) {
          HOSPITAL_MAINT_COST = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'I': {
        if (is_option(opt_line, "INITIATION_JEWELS")) {
          INITIATION_JEWELS = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'J': {
        if (is_option(opt_line, "JEWEL_WEIGHT")) {
          JEWEL_WEIGHT = extract_double_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'L': {
        if (is_option(opt_line, "LAND_SIGHT")) {
          LAND_SIGHT = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'M': {
        if (is_option(opt_line, "MEN_PER_MACHINE")) {
          MEN_PER_MACHINE = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "MAGE_MOVE_FACTOR")) {
          MAGE_MOVE_FACTOR = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "MAGE_JEWELS_MAINT")) {
          MAGE_JEWELS_MAINT = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "MAG_JEWEL_FACTOR")) {
          MAG_JEWEL_FACTOR = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "MAG_MONEY_FACTOR")) {
          MAG_MONEY_FACTOR = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "METAL_WEIGHT")) {
          METAL_WEIGHT = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "MONEY_WEIGHT")) {
          MONEY_WEIGHT = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "MIN_STOP_CIV")) {
          MIN_STOP_CIV = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'O': {
        if (is_option(opt_line, "OCCUPYING_SOLDIERS")) {
          OCCUPYING_SOLDIERS = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'R': {
        if (is_option(opt_line, "REFINERY_FACT")) {
          REFINERY_FACT = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "ROADS_COST_METAL")) {
          ROADS_COST_METAL = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "ROADS_COST_MONEY")) {
          ROADS_COST_MONEY = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "REFINE_COST_METAL")) {
          REFINE_COST_METAL = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "REFINE_COST")) {
          REFINE_COST = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'S': {
        if (is_option(opt_line, "SORCERER_MOVE_FACTOR")) {
          SORCERER_MOVE_FACTOR = extract_int_opt(opt_line);
        } else if (is_option(opt_line, "SPY_SECRECY_FACTOR")) {
          SPY_SECRECY_FACTOR = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "SPY_MONEY_FACTOR")) {
          SPY_MONEY_FACTOR = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "SOLD_EAT_FACTOR")) {
          SOLD_EAT_FACTOR = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "SACRIFICED_FRACT")) {
          SACRIFICED_FRACT = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'T': {
        if (is_option(opt_line, "TECH_METAL_FACTOR")) {
          TECH_METAL_FACTOR = extract_double_opt(opt_line);
        } else if (is_option(opt_line, "TECH_MONEY_FACTOR")) {
          TECH_MONEY_FACTOR = extract_double_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'U': {
        if (is_option(opt_line, "UNIV_MAINT_COST")) {
          UNIV_MAINT_COST = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'V': {
        if (is_option(opt_line, "VAMPIRE_FRACT")) {
          VAMPIRE_FRACT = extract_double_opt(opt_line);
	} else { did = -1; }
        break;
      }
      case 'W': {
        if (is_option(opt_line, "WATER_SIGHT")) {
          WATER_SIGHT = extract_int_opt(opt_line);
	} else { did = -1; }
        break;
      }
      default: { did = -1; }
    }
    if (did == -1 ) {
      fprintf(stderr,"Error: Bad Option %s\n",opt_line);
    }
    did = 0;
  }
  fclose(fopt);
}


/* This reads a sector from a file */
void read_sector(FILE *fp, Ssector *sp)
{
  char tmp_name[NAMELEN];
  char form_str[100];

  sprintf(form_str, "%%[%c-%c]", 1, 255);

  fread(sp, sizeof(Ssector), 1, fp);
  if (sp->name != NULL) {
    fscanf(fp, form_str, tmp_name);
    sp->name = malloc(strlen(tmp_name)+1);
    strcpy(sp->name, tmp_name);
    /* now discard the null char in the input file, since it was
       not read in, but was written out as part of the sector name.
     */
    (void) fgetc(fp);
  }
  convert_point_to_host(&sp->loc, &sp->loc);
  sp->terrain = ntohs(sp->terrain);
  sp->altitude = ntohs(sp->altitude);
  sp->climate = ntohs(sp->climate);
  sp->designation = ntohs(sp->designation);
  sp->soil = ntohs(sp->soil);
  sp->metal = ntohs(sp->metal);
  sp->jewels = ntohs(sp->jewels);
  sp->defense = ntohs(sp->defense);
  sp->roads = ntohs(sp->roads);
  sp->owner = ntohs(sp->owner);
  sp->n_people = ntohl(sp->n_people);
  sp->flags = ntohl(sp->flags);
}

#define GEOMULTCONST 1000000
/* This reads a struct geo from a file.  Note the kludge for doubles. */
void read_geo(FILE *fp, Sgeo *geo)
{
  int x;

  if (debug >= 1) {
    printf("\nReading geography");
  }
  read_int(fp, &geo->topology);
  read_int(fp, &geo->pwater);
  read_int(fp, &x);
  geo->metal_avg = (double)x / (double)GEOMULTCONST;  
  read_int(fp, &x);
  geo->jewel_avg = (double)x / (double)GEOMULTCONST;  
  read_int(fp, &x);
  geo->soil_avg = (double)x / (double)GEOMULTCONST;  
}


void read_nation(Snation *np, FILE *fp, Sworld *wp)
{
  int i, x, y;
  Ssector *sp;			/* for tmp use */
  Sarmy army;			/* for armies */
  struct pt_list *pp;		/* for owned sectors */

    /* here is how we load a nation:  read in the actual nation data
       structure first, and after it read in the various linked lists
       (which are the army list and the list of owned
       points).  This is harder than writing because we must insert
       all into linked lists.
     */

  read_nation_struct(fp, np);

    /* now reset to zero the nation's "current" R&D values:
       that way the special R&D investments of the previous turn
       are zeroed, and only the percent-of-revenue values are saved
     */
  np->cur_mag_r_d = np->cur_mag_r_d_jewels = 0;
  np->cur_tech_r_d = np->cur_tech_r_d_metal = 0;
  np->cur_spy_r_d = 0;

  /* read list of country's armies add each army to the list for
     its nation and for its sector. Special case for first army.
   */
  np->armies = NULL;
  for (i = 0; i < np->n_armies; ++i) {
    read_army(fp, &army);
/*    fread(&army, sizeof(Sarmy), 1, fp); */
    army.next = NULL;
    x = army.pos.x;
    y = army.pos.y;
    sp = &(wp->map[x][y]);
    if (i == 0) {
/*      army.id = 0; */
      np->armies = (Sarmy *) malloc(sizeof(Sarmy));
      *(np->armies) = army;
      np->armies->next = NULL;
    } else {
/*      if (debug) {
	printf("Calling insert_army_nation, id=%d\n", army.id);
      }
*/
/*       insert_army_nation(np, &army, army.id); */
/*      if (debug) {
	printf("Called insert_army_nation.\n");
      }
*/
    }
/*    if (debug) {
      printf("Calling insert_army_sector (%d,%d)\n", sp->loc.x, sp->loc.y);
    }
*/
/*     insert_army_sector(sp, &army); */
  /*  if (debug) {
      printf("Called insert_army_sector.\n");
    }
*/
  }

  /* read list of owned locations (special case for first one) */
  if (np->n_sects > 0) {
    np->ptlist = (struct pt_list *) malloc(sizeof(struct pt_list));
    read_point_list(fp, np->ptlist);
/*    fread(np->ptlist, sizeof(struct pt_list), 1, fp); */
    /*    np->ptlist->pt = np->capital; */
    np->ptlist->next = NULL;
    pp = np->ptlist;
  }
  for (i = 1; i < np->n_sects; ++i) {
    pp->next = (struct pt_list *) malloc(sizeof(struct pt_list));
    read_point_list(fp, pp->next);
/*    fread(pp->next, sizeof(struct pt_list), 1, fp); */
    pp = pp->next;
    pp->next = NULL;
    if (debug >= 3) {
      putchar('s');
    }
  }
}

/* Loads various options form the options file into the user's option record */
void load_options(Snation *np)
{
#if 0
  char opt_file[PATHLEN], opt_line[100];
  FILE *fopt;
  int len;

  init_options(np);
  sprintf(opt_file, "%s/opt.%d", OPT_DIR, np->id);
  if ((fopt = fopen(opt_file,"r")) == NULL) {
    save_options(np);
    return;
  }
  while (fgets(opt_line, 99, fopt) != NULL) {
    if (is_option(opt_line, "EXPERT_MODE: "))
    {
      np->opts->expert_mode = atoi(&(opt_line[13]));
      user.xmode = np->opts->expert_mode;
    } else if (is_option(opt_line, "CIV_MOVEMODE: ")) {
      np->opts->civ_movemode = atoi(&(opt_line[14]));
    } else if (is_option(opt_line, "NEWS_FORWARD: ")) {
      if (opt_line[14] == '\n') { 
        np->opts->news_forward = NULL;
        continue;
      }
      len = strlen(&(opt_line[14]));
      if ((np->opts->news_forward = (char *)malloc((len + 1)* sizeof(char)))
           == NULL) { mem_error(); }
      strcpy(np->opts->news_forward,&(opt_line[14]));
      len = strlen(np->opts->news_forward);
      if (np->opts->news_forward[len - 1] == '\n') {
        np->opts->news_forward[len - 1] = '\0';
      }
    } else if (is_option(opt_line, "MAIL_FORWARD: ")) {
      if (opt_line[14] == '\n') { 
        np->opts->mail_forward = NULL;
        continue;
      }
      len = strlen(&(opt_line[14]));
      if ((np->opts->mail_forward = (char *)malloc((len + 1)* sizeof(char)))
           == NULL) { mem_error(); }
      strcpy(np->opts->mail_forward,&(opt_line[14]));
      len = strlen(np->opts->mail_forward);
      if (np->opts->mail_forward[len - 1] == '\n') {
        np->opts->mail_forward[len - 1] = '\0';
      }
    } else if (is_option(opt_line, "MAIL_READER: ")) {
      if (opt_line[13] == '\n') { 
        np->opts->mail_reader = NULL;
        continue;
      }
      len = strlen(&(opt_line[13]));
      if ((np->opts->mail_reader = (char *)malloc((len + 1)* sizeof(char)))
           == NULL) { mem_error(); }
      strcpy(np->opts->mail_reader,&(opt_line[13]));
      len = strlen(np->opts->mail_reader);
      if (np->opts->mail_reader[len - 1] == '\n') {
        np->opts->mail_reader[len - 1] = '\0';
      }
    } else if (is_option(opt_line, "OPTS_EDITOR: ")) {
      if (opt_line[13] == '\n') { 
        np->opts->editor = NULL;
        continue;
      }
      len = strlen(&(opt_line[13]));
      if ((np->opts->editor = (char *)malloc((len + 1)* sizeof(char)))
           == NULL) { mem_error(); }
      strcpy(np->opts->editor,&(opt_line[13]));
      len = strlen(np->opts->editor);
      if (np->opts->editor[len - 1] == '\n') {
        np->opts->editor[len - 1] = '\0';
      }
    } else {
      fprintf(stderr,"Error: Bad Option %s\n",opt_line);
    }
  }
  fclose(fopt);
#endif /* 0 */
}


int extract_int_opt(char *string)
/* Pull an integer option out of a string. */
{
  int rtvl = 0;
  char *pos = strchr(string, ':');

  pos++;
  sscanf(pos, "%d",&rtvl);
  
  return rtvl;
}

double extract_double_opt(char *string)
/* Pull an double option out of a string. */
{
  double rtvl = 0.0;
  char *pos = strchr(string, ':');

  pos++;
  sscanf(pos, "%lf",&rtvl);
  
  return rtvl;
}


/* Convert from regular to network byte order */
void convert_point_to_net(Pt *to, Pt *from)
{
  to->x = htonl(from->x);
  to->y = htonl(from->y);
}

/* Convert from host to netowrk byte order */
void convert_cargo_to_net(Scargo *to, Scargo *from)
{
  to->money = htonl(from->money);
  to->metal = htonl(from->metal);
  to->jewels = htonl(from->jewels);
  to->food = htonl(from->food);
  to->people = htonl(from->people);
  to->army = htonl(from->army);
  convert_point_to_net(&(to->title), &(from->title));
}

/* Convert to host from network byte order */
void convert_point_to_host(Pt *to, Pt *from)
{
  to->x = ntohl(from->x);
  to->y = ntohl(from->y);
}

/* Convert to host from netowrk byte order */
void convert_cargo_to_host(Scargo *to, Scargo *from)
{
  to->money = ntohl(from->money);
  to->metal = ntohl(from->metal);
  to->jewels = ntohl(from->jewels);
  to->food = ntohl(from->food);
  to->people = ntohl(from->people);
  to->army = ntohl(from->army);
  convert_point_to_net(&(to->title), &(from->title));
}


/* Read a nation structure in from file */
void read_nation_struct(FILE *fp, Snation *np)
{
  int rtvl;

  rtvl = fread(np, sizeof(Snation), 1, fp);
  convert_point_to_host(&np->capital, &np->capital);
  convert_race_to_host(&np->race, &np->race);
  convert_const_to_host(&np->consts, &np->consts);
  np->id = ntohl(np->id);
  np->taxes = ntohl(np->taxes);
  np->taxtype = ntohl(np->taxtype);
  np->charity = ntohl(np->charity);
  np->money = ntohl(np->money);
  np->jewels = ntohl(np->jewels);
  np->metal = ntohl(np->metal);
  np->food = ntohl(np->food);
  np->n_sects = ntohl(np->n_sects);
  np->tech_r_d = ntohl(np->tech_r_d);
  np->tech_r_d_metal = ntohl(np->tech_r_d_metal);
  np->mag_r_d = ntohl(np->mag_r_d);
  np->mag_r_d_jewels = ntohl(np->mag_r_d_jewels);
  np->spy_r_d = ntohl(np->spy_r_d);
  np->cn_flag = ntohl(np->cn_flag);
  /* np->cn_agg = ntohl(np->cn_agg);
  np->cn_exp = ntohl(np->cn_exp);
  np->cn_iso = ntohl(np->cn_iso); */
  np->tech_skill = ntohl(np->tech_skill);
  np->mag_skill = ntohl(np->mag_skill);
  np->farm_skill = ntohl(np->farm_skill);
  np->mine_skill = ntohl(np->mine_skill);
  np->spell_pts = ntohl(np->spell_pts);
  np->combat_bonus = ntohl(np->combat_bonus);
  np->spy = ntohl(np->spy);
  np->secrecy = ntohl(np->secrecy);
  np->n_armies = ntohl(np->n_armies);
  np->cur_mag_r_d = ntohl(np->cur_mag_r_d);
  np->cur_mag_r_d_jewels = ntohl(np->cur_mag_r_d_jewels);
  np->cur_tech_r_d = ntohl(np->cur_tech_r_d);
  np->cur_tech_r_d_metal = ntohl(np->cur_tech_r_d_metal);
  np->cur_spy_r_d = ntohl(np->cur_spy_r_d);
}


/* This reads an army structure in from file */
int read_army(FILE *fp, Sarmy *ap)
{
  int rtvl;

  fread(ap, sizeof(Sarmy), 1, fp);
  ap->n_soldiers = ntohl(ap->n_soldiers);
  ap->status = ntohl(ap->status);
  ap->id = ntohl(ap->id);
  ap->owner = ntohl(ap->owner);
  ap->mvpts = ntohl(ap->mvpts);
  ap->mvratio = ntohl(ap->mvratio);
  ap->flags = ntohl(ap->flags);
  ap->sp_bonus = ntohl(ap->sp_bonus);
  ap->money_maint = ntohl(ap->money_maint);
  ap->metal_maint = ntohl(ap->metal_maint);
  ap->jewel_maint = ntohl(ap->jewel_maint);
  ap->spell_pts_maint = ntohl(ap->spell_pts_maint);
  convert_point_to_host(&(ap->pos), &(ap->pos));
  convert_cargo_to_host(&(ap->cargo),&(ap->cargo));
  return rtvl;
}


/* This writes a cargo out to file */
int read_cargo(FILE *fp, Scargo *cargo)
{
  int rtvl;

  rtvl = fread(cargo, sizeof(Scargo), 1, fp);
  convert_cargo_to_host(cargo, cargo);
  return rtvl;
}

/* Reads a point in from file */
void read_point_list(FILE *fp, struct pt_list *plist)
{
  fread(plist, sizeof(struct pt_list), 1, fp);
  convert_point_to_net(&(plist->pt), &(plist->pt));
}

/* Converts a race structure to host format */
void convert_race_to_host(Srace *to, Srace *from)
{
  strcpy(to->name, from->name);
  to->mark = from->mark;
  to->strength = ntohl(from->strength);
  to->repro = ntohl(from->repro);
  to->mortality = ntohl(from->mortality);
  to->intel = ntohl(from->intel);
  to->speed = ntohl(from->speed);
  to->stealth = ntohl(from->stealth);
  to->pref_alt = ntohl(from->pref_alt);
  to->pref_terrain = ntohl(from->pref_terrain);
  to->pref_climate = ntohl(from->pref_climate);
  to->mag_apt = ntohl(from->mag_apt);
  to->farming = ntohl(from->farming);
  to->mining = ntohl(from->mining);
}


void convert_const_to_net(to, from)
Sconstruction *to, *from;
{ 
  to->roads = htons(from->roads);
  to->forts = htons(from->forts);
  to->reserved = htons(from->reserved);
  to->flags = htonl(from->flags);
}

void convert_const_to_host(Sconstruction *to, Sconstruction *from)
/* Sconstruction *to, *from; */
{ 
  to->roads = ntohs(from->roads);
  to->forts = ntohs(from->forts);
  to->reserved = ntohs(from->reserved);
  to->flags = ntohl(from->flags);
}
