#include <stdio.h>
#include <fcntl.h>
#include <string.h>
#include <stdlib.h>
#include <unistd.h>
#include <signal.h>
#include <sys/types.h>
#include <sys/socket.h>
#include <sys/time.h>
#include <netinet/in.h>
#include <netdb.h>
#include <sys/ioctl.h>

#include <opt.h>

#define TRUE 1

#define DEBUG

#include "dom_net.h"
#include "user.h"
#include "dom_world.h"
#include "RWfile.h"

/* global variables */

/* variables set by opt */
int port = DOMINION_DEFAULT_PORT; /* this is the host form of the integer */
int do_background_self = 0;
int debug = 0;

/* other global variables */
Sworld world;
Snation *nation_list;
int n_nations = 0;
int main_socket = -1;
Suser this_user;
int terr_file_format, nat_file_format;

void do_server_session(int msgsock, struct sockaddr_in sa);
void parse_options(int argc, char *argv[]);
void terminal_detach();
void background_self();
int parse_input(char *buf, int n_read, int msgsock);
void prepare_signals();
void prepare_user();


/* This grows out of the standerd Berkeley server program: it sets up
   a socket at a given port, listens on it, accepts a connection, and
   then runs the Dominion server functions. */
int main(int argc, char *argv[])
{
  int sock, length;
  struct sockaddr_in sa;
  int msgsock;
  fd_set ready;
  struct timeval to;

  parse_options(argc, argv);

  /* preliminary stuff */
  prepare_signals();

  /* set up the server's user structure */
  prepare_user();

  /* Name socket using wildcards */
  bzero((char *) &sa, sizeof(sa));
  sa.sin_family = AF_INET;
  sa.sin_addr.s_addr = INADDR_ANY;
  sa.sin_port = port;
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
  printf("Socket has port #%d\n", ntohs(sa.sin_port));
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
  } while (TRUE);
  return 0;
}

/* do_server_session() -- runs the main server functions.  It forks
   itself off to do the job, so the end of this function (when
   executed by the child) has an exit(0).  */
void do_server_session(int msgsock, struct sockaddr_in sa)
{
  char buf[1024];
  int n_read;
  char hostname[NAMELEN];
#define FORK_SERVER
#ifdef FORK_SERVER
  int child_pid;
#endif /* FORK_SERVER */
  int done = 0;

#ifdef FORK_SERVER
  if ((child_pid = fork()) == -1) {
    perror("fork");
  } else if (child_pid > 0) {	/* parent gets child pid */
    return;
  }
#endif /* FORK_SERVER */

  /* now disassociate from the controlling terminal */
  terminal_detach();

  /* give a welcoming message */
  gethostname(hostname, NAMELEN-1);
  sock_print(msgsock, "sssssds", "# ", hostname,
	     " - dominion server, version ", "3.0-interim",
	     ", on port ", ntohs(sa.sin_port), "\n");
  sock_print_str(msgsock,
		 "# type HELP for a list of possible commands\n");
  sock_print_str(msgsock, "OK\n");
  if (msgsock == -1) {
    perror("accept");
  } else do {
    bzero(buf, sizeof(buf));
    if ((n_read = read(msgsock, buf, 1024)) < 0) {
      perror("reading stream message");
    } else if (n_read == 0) {
      printf("Ending connection\n");
      fflush(stdout);
    } else {
      printf("msgsock=%d --> %s\n", msgsock, buf);
      printf("about to parse the received message\n");
      done = parse_input(buf, n_read, msgsock);
#ifndef FORK_SERVER
      done = 0;			/* never close if we don't fork */
#endif /* ! FORK_SERVER */
      fflush(stdout);
    }
  } while ((n_read > 0) && (!done));

  /* clean exit from the child process */
  /* FIXME: this is still not clean; zombies are left over */
#ifdef FORK_SERVER
  shutdown(msgsock, 2);
  exit(0);
#endif /* FORK_SERVER */
}

void terminal_detach()
{
  int tty_fd;

  if (debug) {
    close(0);
    close(1);
    close(2);

    open("/", O_RDONLY);
    dup2(0, 1);
    dup2(0, 2);

    tty_fd = open("/dev/tty", O_RDWR);
    if (tty_fd >= 0) {
      ioctl(tty_fd, TIOCNOTTY, 0);
      close(tty_fd);
    }
  }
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

void int_handler()
{
  printf("just got an interrupt; shutting down the main socket\n");
  if (main_socket != -1) {
    printf("shutting down main socket...\n");
    shutdown(main_socket, 2);
  }
  exit(1);
}

void prepare_signals()
{
  signal(SIGTERM, int_handler);	/* control-C */
  /*   signal(SIGQUIT, int_handler); */
  signal(SIGINT, int_handler);	/* kill from the shell with no args */
}

/* parse_options() -- use James Theiler's opt package to parse long
   and short options */
void parse_options(int argc, char *argv[])
{
  optrega(&port, OPT_INT, 'p', "port", "Port");
/*   opt_alias('p', "port"); */
  optrega(&do_background_self, OPT_FLAG, 'b', "background", "Background");
/*   opt_alias('b', "background"); */
  optrega(&debug, FLAG, 'd', "debug", "Debug");
/*   opt_alias('d', "debug"); */
  getopts(argc, argv);
  /* at this point, port is still in host byte order, so now I change
     to network byte order */
  port = htons(port);
}

void prepare_user()
{
  this_user.nation_name[0] = '\0';
  this_user.is_auth = 0;	/* not yet authenticated */
  strcpy(this_user.client_info, "client not yet identified");

  /* FIXME: make sure that read_world should be done before forking,
     so we don't have to read it from file many times, and startup is
     faster */
  terr_read_world(&world, &terr_file_format);
  nation_list = (Snation *) malloc(1*sizeof(Snation));
  n_nations = nat_read_all(&nation_list, &nat_file_format);
}
