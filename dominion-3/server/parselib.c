#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <signal.h>
#include <sys/socket.h>

#include "dom_net.h"
#include "dom_world.h"
#include "user.h"

extern Sworld world;

#define CMD_NAME_LEN 100
#define CMD_FLAG_PRIV 0x0001

extern int n_nations;
extern Snation *nation_list;

static int global_done = 0;

struct s_cmd
{
  char name[CMD_NAME_LEN];
  void (*proc)(int sock, char *line, struct s_cmd *self);
  int n_args;		/* how many arguments *beyond* the standard ones */
  unsigned flags;
};

typedef struct s_cmd Scmd;

void cmd_help(int sock, char *line, Scmd *self);
void cmd_quit(int sock, char *line, Scmd *self);
void cmd_close(int sock, char *line, Scmd *self);
void cmd_shutdown(int sock, char *line, Scmd *self);
void cmd_set_login(int sock, char *line, Scmd *self);
void cmd_passwd(int sock, char *line, Scmd *self);
void cmd_auth_p(int sock, char *line, Scmd *self);
void cmd_get_current_nation(int sock, char *line, Scmd *self);
void cmd_get_sector_info(int sock, char *line, Scmd *self);
void cmd_set_client_info(int sock, char *line, Scmd *self);
void cmd_get_client_info(int sock, char *line, Scmd *self);
void cmd_get_world_size(int sock, char *line, Scmd *self);
void cmd_get_nation_list(int sock, char *line, Scmd *self);
void cmd_get_point_list(int sock, char *line, Scmd *self);
void cmd_get_point_list(int sock, char *line, Scmd *self);
void cmd_get_legal_moves(int sock, char *line, Scmd *self);

Scmd commands[] = {{"HELP", cmd_help, 0, 0},
		   {"QUIT", cmd_quit, 0, 0},
		   {"CLOSE", cmd_close, 0, 0},
		   {"SHUTDOWN", cmd_shutdown, 0, CMD_FLAG_PRIV},
		   {"SET_LOGIN", cmd_set_login, 1, 0},
		   {"PASSWD", cmd_passwd, 1, 0},
		   {"PASSWORD", cmd_passwd, 1, 0},
		   {"AUTH?", cmd_auth_p, 0, 0},
		   {"GET_CURRENT_NATION", cmd_get_current_nation, 0, 0},
		   {"SET_CLIENT_INFO", cmd_set_client_info, 0, 0},
		   {"GET_CLIENT_INFO", cmd_get_client_info, 0, 0},
		   {"GET_WORLD_SIZE", cmd_get_world_size, 0, 0},
		   {"GET_NATION_LIST", cmd_get_nation_list, 0, 0},
		   {"GET_POINT_LIST", cmd_get_point_list, 0, 0},
		   {"GET_SECTOR_INFO", cmd_get_sector_info, 2, 0},
		   {"GET_LEGAL_MOVES", cmd_get_legal_moves, 1, 0}};
#define N_CMDS (sizeof(commands)/sizeof(Scmd))

/* parses a message from the client */
int parse_input(char *buf, int n_read, int msgsock)
{
  int i;

/*   void (*cmd_proc)(); */

  global_done = 0;

  for (i = 0; i < sizeof(commands)/sizeof(Scmd); ++i) {
    if (strncmp(commands[i].name, buf, strlen(commands[i].name)) == 0) {
      printf("found it -- about to execute: %s\n", commands[i].name);
      buf[n_read-1] = '\0';
      commands[i].proc(msgsock, buf, &(commands[i]));
      return global_done;
    }
  }
  printf("unknown command\n");
/*   write(msgsock, "unknown command ", strlen("unknown command ")); */
/*   write(msgsock, buf, n_read); */
  sock_print(msgsock, "s", "unknown command\n");
  sock_print_str(msgsock, "OK\n");

  return global_done;
}

void cmd_help(int sock, char *line, Scmd *self)
{
  int i;

  sock_print_str(sock, "Available commands:\n");
  for (i = 0; i < N_CMDS; ++i) {
    printf("    %s\n", commands[i].name);
    sock_print(sock, "ssds", commands[i].name, " -- [",
	       commands[i].n_args, "] arguments\n");
  }
  sock_print_str(sock, "OK\n");
}
void cmd_quit(int sock, char *line, Scmd *self)
{
  sock_print_str(sock, "received a QUIT\n");
/*   sock_print_str(sock, "# you just resquested a QUIT\n"); */
/*   sock_print_str(sock, "OK\n"); */
  global_done = 1;
}
void cmd_close(int sock, char *line, Scmd *self)
{
  printf("socket number is %d\n", sock);
  fflush(stdout);
/*   sock_print_str(sock, "# received a CLOSE\n"); */
/*   sock_print_str(sock, "OK\n"); */
  global_done = 1;
}
void cmd_shutdown(int sock, char *line, Scmd *self)
{
  sock_print_str(sock, "shutting down server\n");
  printf("got a request to exit; doing so now...\n");
  if (main_socket != -1) {
    printf("shutting down child and parent...\n");
/*     shutdown(sock, 2); */
/*     shutdown(main_socket, 2); */
  }
  sock_print_str(sock, "OK\n");
  kill(getppid(), SIGINT);
  exit(0);
}
void cmd_set_login(int sock, char *line, Scmd *self)
{
  char login_name[NAMELEN];

  strncpy(login_name, strtok(line, " "), NAMELEN-1);
  strncpy(login_name, strtok(NULL, " "), NAMELEN-1);
  if (login_name[strlen(login_name)-1] == '\r') {
    login_name[strlen(login_name)-1] = '\0';
  }
  if (login_name[strlen(login_name)-1] == '\n') {
    login_name[strlen(login_name)-1] = '\0';
  }

  if (nation_exists(login_name)) {
    sock_print_str(sock, "# welcome, user ");
    sock_print_str(sock, login_name);
    sock_print_str(sock, "\n");
    sock_print_str(sock, "OK\n");
    strcpy(this_user.nation_name, login_name);
  } else {
    sock_print_str(sock, "# sorry, dude: ");
    sock_print_str(sock, login_name);
    sock_print_str(sock, "is not a valid nation\n");
    sock_print_str(sock, "OK\n");
  }
}
void cmd_passwd(int sock, char *line, Scmd *self)
{
  char pass[NAMELEN];

  strncpy(pass, strtok(line, " "), NAMELEN-1);
  strncpy(pass, strtok(NULL, " "), NAMELEN-1);
  if (pass[strlen(pass)-1] == '\r') {
    pass[strlen(pass)-1] = '\0';
  }
  if (pass[strlen(pass)-1] == '\n') {
    pass[strlen(pass)-1] = '\0';
  }

  sock_print(sock, "sss", "# you chose password ", pass, "\n");
  if (passwd_is_correct(this_user.nation_name, pass)) {
    this_user.is_auth = 1;
    printf("user properly authenticated with password %s\n", pass);
    sock_print_str(sock, "authentication successful\n");
  } else {
    printf("authentication failed, password typed was %s\n", pass);
    this_user.is_auth = 0;
    sock_print_str(sock, "authentication failed\n");
  }
  sock_print_str(sock, "OK\n");
}

void cmd_auth_p(int sock, char *line, Scmd *self)
{
  if (this_user.is_auth) {
    sock_print_str(sock, "AUTH TRUE\n");
  } else {
    sock_print_str(sock, "AUTH FALSE\n");
  }
  sock_print_str(sock, "OK\n");
}
void cmd_get_current_nation(int sock, char *line, Scmd *self)
{
  sock_print_str(sock, this_user.nation_name);
  sock_newline(sock);
  sock_print_str(sock, "OK\n");
}
void cmd_set_client_info(int sock, char *line, Scmd *self)
{
  char rest_of_line[NAMELEN];

  strcpy(rest_of_line, line + strlen(self->name) + 1);
  strcpy(this_user.client_info, rest_of_line);
  printf("client_info is %s\n", this_user.client_info);
  sock_print_str(sock, "OK\n");
}

void cmd_get_client_info(int sock, char *line, Scmd *self)
{
  sock_print(sock, "sss", "Client identified itself as ",
	     this_user.client_info, "\n");
  sock_print_str(sock, "OK\n");
}

void cmd_get_world_size(int sock, char *line, Scmd *self)
{
  printf("world size is\n");
  printf("%d %d\n", world.xsize, world.ysize);
  sock_print_str(sock, "world size is\n");
  sock_print(sock, "dsds", world.xsize, " ", world.ysize, "\n");

  sock_print_str(sock, "OK\n");
}

void cmd_get_nation_list(int sock, char *line, Scmd *self)
{
  int i;

  printf("nation list is\n");
  for (i = 0; i < n_nations; ++i) {
    printf("%s\n", nation_list[i].name);
    sock_print_str(sock, nation_list[i].name);
    sock_print_str(sock, "\n");
  }
  sock_print_str(sock, "OK\n");
}

void cmd_get_point_list(int sock, char *line, Scmd *self)
{
  int i;
  Snation *np;
  struct pt_list *ptlist;

  if ((np = get_nation(this_user.nation_name)) == NULL) {
    sock_print_str(sock, "ERROR: user not validated\n");
  } else {
    sock_print_str(sock, "# point list is\n");
    printf("# point list is\n");
    ptlist = np->ptlist;
    while (ptlist) {
      sock_print(sock, "dsds", ptlist->pt.x, " ", ptlist->pt.y, "\n");
      printf("%d %d\n", ptlist->pt.x, ptlist->pt.y);
      ptlist = ptlist->next;
    }
  }
  sock_print_str(sock, "OK\n");
}

void cmd_get_sector_info(int sock, char *line, Scmd *self)
{
  int x, y;
  char rest_of_line[NAMELEN];

  strcpy(rest_of_line, line + strlen(self->name) + 1);
  sscanf(rest_of_line, "%d%d", &x, &y);
  /* FIXME: for now I just return the whole thing with no attention to
     security; what I should really do is: (1) convert from user's
     coordinates to absolute coordinates; (2) check how much info the
     user is really allowed to know. */
/*   x = 12; */
/*   y = 13; */
  sock_print(sock, "sds", "X: ", world.map[x][y].x, "\n");
  sock_print(sock, "sds", "Y: ", world.map[x][y].y, "\n");
  sock_print(sock, "sds", "TERRAIN: ", world.map[x][y].terrain, "\n");
  sock_print(sock, "sds", "ALTITUDE: ", world.map[x][y].altitude, "\n");
  sock_print(sock, "sds", "CLIMATE: ", world.map[x][y].climate, "\n");
  sock_print(sock, "sds", "DESIGNATION: ", world.map[x][y].designation, "\n");
  sock_print(sock, "sds", "SOIL: ", world.map[x][y].soil, "\n");
  sock_print(sock, "sds", "METAL: ", world.map[x][y].jewels, "\n");
  sock_print(sock, "sds", "DEFENSE: ", world.map[x][y].defense, "\n");
  sock_print(sock, "sds", "ROADS: ", world.map[x][y].roads, "\n");
  sock_print(sock, "sds", "OWNER: ", world.map[x][y].owner, "\n");
  sock_print(sock, "sds", "N_PEOPLE: ", world.map[x][y].n_people, "\n");
  sock_print(sock, "sds", "FLAGS: ", world.map[x][y].flags, "\n");
  sock_print_str(sock, "OK\n");
}

void cmd_get_legal_moves(int sock, char *line, Scmd *self)
{
  sock_print_str(sock, "LEGAL_MOVES not yet implemented\n");
  sock_print_str(sock, "OK\n");
}
