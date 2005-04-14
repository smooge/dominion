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

#include "world.h"

#define DOMINION_DEFAULT_PORT 8980
int port = DOMINION_DEFAULT_PORT; /* this is the host form of the integer */

World *worldp;

void background_self();
void do_server_session(int msgsock, struct sockaddr_in sa);
int Authenticate(FILE *fpr,FILE *fpw);

int main(int argc, char *argv[])
{
  int do_background_self = 0;
  fd_set ready;
  struct timeval to;
  struct sockaddr_in sa;
  int msgsock;
  int sock, length;
  int main_socket = -1;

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
  if (pid != 0) {		/* parent */
    exit(0);
  }
}

void do_server_session(int msgsock, struct sockaddr_in sa)
{

  FILE *fpw, *fpr;
  printf("Running server session...\n");
  /*   write(msgsock, "dude\n", 5); */
  fpw = fdopen(msgsock, "a");
  fpr = fdopen(msgsock, "r");
  fprintf(fpw, "Please enter your user name\n:");
  fflush(fpw);
   Authenticate(fpr, fpw);
}


/*Authenticaton*/
int Authenticate(FILE *fpr,FILE *fpw)  
{
  int i;
  int nation_id = -1;
  char str[1000];
  fscanf(fpr, "%s", str);
  printf("the user typed <%s>\n", str);
  for (i = 0; i < worldp->n_nations; ++i) {
    printf("%d %s\n", i, worldp->nations[i].name);
    if (strcmp(str, worldp->nations[i].name) == 0) {
      printf("Dude, the nation %s is recognized\n", str);
      fprintf(fpw, "SELF_IDENTITY %s OK\n", str);
      nation_id = worldp->nations[i].id;
      return 1;
      break;
    }
  }
  fprintf(fpw, "UNKNOWN_NATION SELF_IDENTITY %s\n", str);
  fflush(fpw);
  return 0;

}
void get_request(FILE *fpr,FILE *fp)
{
}
