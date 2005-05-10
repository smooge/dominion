#include <stdio.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <assert.h>
#include <strings.h>
#include <stdlib.h>
#include <unistd.h>
#include <string.h>
#include <ctype.h>
#include <stdarg.h>

#include "world.h"

#define INPUT_STR_LEN 10000
#define OUTPUT_STR_LEN 10000
#define SERVER_OUTPUT_TERMINATOR ("#SERVER_OUTPUT_COMPLETE\n")

#define DOMINION_DEFAULT_PORT 8980
int port = DOMINION_DEFAULT_PORT; /* this is the host form of the integer */

static World *worldp;
static int current_msg_socket = -1;
static int current_nation_id = -1;

void background_self();
void do_server_session(int msgsock, struct sockaddr_in sa);
int Authenticate(FILE *fpr,FILE *fpw);
void get_request(FILE *fpr,FILE *fpw, char *str);
void execute_request(FILE *fpr,FILE *fpw, char *str);
void server_output(FILE *fpw, char *str);
void server_output_terminator(FILE *fpw, char *str);
int get_current_nation_id();

void exe_get_nations_list(FILE *fpr, FILE *fpw, char *args_str);
void exe_get_nation_info(FILE *fpr, FILE *fpw, char *args_str);
void exe_get_sector_info(FILE *fpr, FILE *fpw, char *args_str);
void exe_get_world_size(FILE *fpr, FILE *fpw, char *args_str);
void exe_get_point_list(FILE *fpr, FILE *fpw, char *args_str);
void exe_quit(FILE *fpr, FILE *fpw, char *args_str);

int main(int argc, char *argv[])
{
  int do_background_self = 0;
  fd_set ready;
  struct timeval to;
  struct sockaddr_in sa;
  int msgsock;
  int sock, length;
  int main_socket = -1;
  unsigned sock_opt;

  worldp = world_read("dom_world");
  assert(worldp);
  world_print_nation(worldp);

  /* Name socket using wildcards */
  bzero((char *) &sa, sizeof(sa));
  sa.sin_family = AF_INET;
  sa.sin_addr.s_addr = INADDR_ANY;
  sa.sin_port = htons(port);
/*   server.sin_port = 0; */

  /* Create socket */
  sock = socket(AF_INET, SOCK_STREAM, 0);
  main_socket = sock;
  if (sock < 0) {
    perror("opening stream socket");
    exit(1);
  }
  sock_opt = 1;
  if (setsockopt(main_socket, SOL_SOCKET, SO_REUSEADDR,
                 (char*)&sock_opt, sizeof(sock_opt)) < 0) {
    perror("server.c: setsockopt");
  }

  /* bind socket to the address sa, set above */
  if (bind(sock, (struct sockaddr *) &sa, sizeof(sa))) {
    perror("binding stream socket");
    exit(1);
  }
  /* Find out assigned port number and print it out */
  length = sizeof(sa);
  if (getsockname(sock, (struct sockaddr *) &sa, &length)) {
    perror("getting socket name");
    exit(1);
  }
  printf("Server listening for clients on port #%d\n", ntohs(sa.sin_port));
  fflush(stdout);

  /* now background yourself */
  if (do_background_self) {
    background_self();
  }

  /* Start accepting connections */
  listen(sock, 5);
  do {
    FD_ZERO(&ready);
    FD_SET(sock, &ready);
    to.tv_sec = 5;
/*     if (select(sock + 1, &ready, NULL, NULL, &to) < 0) { */
    if (select(sock + 1, &ready, NULL, NULL, NULL) < 0) {
      perror("select");
      continue;
    }
    if (FD_ISSET(sock, &ready)) {
      msgsock = accept(sock, (struct sockaddr *)0, (int *)0);
      current_msg_socket = msgsock;
      printf("connection has been accepted\n");
      do_server_session(msgsock, sa);
    } else {
      printf("Do something else\n");
      fflush(stdout);
    }
  } while (1);
  return 0;
}


/* background yourself by invoking fork, and parent exits while child
   continues the computation */
void background_self()
{
  int pid;
  
  if ((pid = fork()) == -1) {
    perror("fork");
    exit(1);
  }
  if (pid != 0) {		/* Parent */
    exit(0);
  }
}

/* workhorse to handle a connection */
void do_server_session(int msgsock, struct sockaddr_in sa)
{
  int done = 0;
  int auth_result;
  FILE *fpw, *fpr;

  printf("Running server session...\n");
  /*   write(msgsock, "dude\n", 5); */
  fpw = fdopen(msgsock, "a");
  fpr = fdopen(msgsock, "r");
  auth_result = Authenticate(fpr, fpw);
  printf("auth result was %d\n", auth_result);
  do {
    char req_str[INPUT_STR_LEN];
    get_request(fpr, fpw, req_str);

/*     parse_request(); */

    execute_request(fpr, fpw, req_str);
  } while (!done);
}


/*Authenticaton*/
int Authenticate(FILE *fpr,FILE *fpw)  
{
  int i;
  int nation_id = -1;
  char str[INPUT_STR_LEN];
  char output_str[OUTPUT_STR_LEN];

  sprintf(output_str, "login:\n");
  server_output_terminator(fpw, output_str);

  fscanf(fpr, "%s", str);
  printf("the user typed <%s>\n", str);

  for (i = 0; i < worldp->n_nations; ++i) {
    printf("%d %s\n", i, worldp->nations[i].name);
    if (strcmp(str, worldp->nations[i].name) == 0) {
      printf("Dude, the nation %s is recognized\n", str);
      sprintf(output_str, "LOGIN <%s> OK\n", str);
      server_output_terminator(fpw, output_str);
      nation_id = worldp->nations[i].id;
      return 1;
    }
  }
  sprintf(output_str, "UNKNOWN_NATION SELF_IDENTITY %s\n", str);
  server_output_terminator(fpw, output_str);
  return 0;
  
}

/*Request handler*/
void get_request(FILE *fpr, FILE *fpw, char *str)
{
/*   fscanf(fpr, "%s",str); */
  fgets(str, INPUT_STR_LEN-1, fpr);
}

void execute_request(FILE *fpr,FILE *fpw, char *str)
{
  int i;
  char cmd_str[INPUT_STR_LEN];
/*   char output_str[OUTPUT_STR_LEN]; */
  char *args_str;

  struct s_command_map {
/*     char cmd_name[INPUT_STR_LEN]; */
    char *cmd_name;
    void (*cmd_ptr)(FILE *fpr, FILE *fpw, char *args_str);
  };
  static struct s_command_map command_table[] =
    {
      {"GET_NATIONS_LIST", exe_get_nations_list},
      {"GET_NATION_INFO", exe_get_nation_info},
      {"GET_SECTOR_INFO", exe_get_sector_info},
      {"GET_WORLD_SIZE", exe_get_world_size},
      {"GET_POINT_LIST", exe_get_point_list},
      {"QUIT", exe_quit}
    };      

  /* remove trailing white space/newlines/etc... */
  while (isspace(str[strlen(str)-1])) {
    str[strlen(str)-1] = '\0';
  }
  printf("dude, he requested <%s>\n",str);
/*   sprintf(output_str, "# you requested <%s>\n", str); */
/*   server_output(fpw, output_str); */
  /* now we parse commands */
  
  sscanf(str, "%s", cmd_str);
  printf("str is <%s>, cmd_str is <%s>\n", str, cmd_str);
  if (strlen(str) == strlen(cmd_str)) {
    /* is it just a command with no args? */
/*     printf("dude, no args\n"); */
    args_str = NULL;
  } else {
    args_str = str + strlen(cmd_str);
    printf("args are <%s>\n",args_str);
  }
  fflush(fpw);
  /* now run through the list of possible commands and see if we have
     a match */
  for (i = 0; i < sizeof(command_table)/sizeof(struct s_command_map);
       ++i) {
    if (strncmp(cmd_str, command_table[i].cmd_name,
                strlen(command_table[i].cmd_name)) == 0) {
      command_table[i].cmd_ptr(fpr, fpw, args_str);
    }
  }
    
#if 0
  if (strncmp(cmd_str, "GET_NATIONS_LIST",
              strlen("GET_NATIONS_LIST")) == 0) {
    exe_get_nations_list(fpr, fpw, args_str);
  } else if (strncmp(cmd_str, "GET_NATION_INFO",
                     strlen("GET_NATION_INFO")) == 0) {
    exe_get_nation_info(fpr, fpw, args_str);
  } else if (strncmp(cmd_str, "GET_SECTOR_INFO",
                     strlen("GET_SECTOR_INFO")) == 0) {
    exe_get_sector_info(fpr, fpw, args_str);
  } else if (strncmp(cmd_str, "GET_WORLD_SIZE",
                     strlen("GET_WORLD_SIZE")) == 0) {
    exe_get_world_size(fpr, fpw, args_str);
  } else if (strncmp(cmd_str, "GET_POINT_LIST",
                     strlen("GET_POINT_LIST")) == 0) {
    exe_get_point_list(fpr, fpw, args_str);
  } else if (strncmp(cmd_str, "QUIT",
                     strlen("QUIT")) == 0) {
    exe_quit(fpr, fpw, args_str);
  } else {
    sprintf(output_str, "ERROR: unknown command %s\n", cmd_str);
    server_output(fpw, output_str);
  }
#endif /* 0 */
  server_output_terminator(fpw, "");
}

void server_output(FILE *fpw, char *str)
{
  fwrite(str, strlen(str), 1, fpw);
  fflush(fpw);
}

void server_output_terminator(FILE *fpw, char *str)
{
  server_output(fpw, str);
  fwrite(SERVER_OUTPUT_TERMINATOR, strlen(SERVER_OUTPUT_TERMINATOR),
         1, fpw);
  fflush(fpw);
}

/* void server_output_printf(FILE *fpw, char *fmt, ...) */
/* { */
/*   va_list ap; */
/*   va_start(ap, count); */
/*   fwrite(str, strlen(str), 1, fpw); */
/*   fwrite(SERVER_OUTPUT_TERMINATOR, strlen(SERVER_OUTPUT_TERMINATOR), */
/*          1, fpw); */
/* } */

int get_current_msg_socket()
{
  return current_msg_socket;
}

void server_close_socket()
{
  int socket = get_current_msg_socket();
  shutdown(socket, SHUT_RDWR);
}

World *get_world_ptr()
{
  return worldp;
}

int get_current_nation_id()
{
  return current_nation_id;
}
