#include <sys/types.h>
#include <sys/socket.h>
#include <netinet/in.h>
#include <netdb.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include <stdlib.h>

#include "dom_net.h"

int main_socket = -1;

/* This program creates a socket and initiates a connection with the
   socket given in the command line.  One message is sent over the
   connection and then the socket is closed, ending the
   connection. The form of the command line is streamwrite hostname
   portnumber */
int main(argc, argv)
     int argc;
     char *argv[];
{
  int sock;
  struct sockaddr_in server;
  struct hostent *hp, *gethostbyname();

  if (argc != 3) {
    fprintf(stderr, "usage: %s host port\n", argv[0]);
    exit(1);
  }

  /* Create socket */
  sock = socket(AF_INET, SOCK_STREAM, 0);
  if (sock < 0) {
    perror("opening stream socket");
    exit(1);
  }
  /* Connect socket using name specified by command line. */
  server.sin_family = AF_INET;
  hp = gethostbyname(argv[1]);
  if (hp == 0) {
    fprintf(stderr, "%s: unknown host\n", argv[1]);
    exit(2);
  }
  bcopy(hp->h_addr, &server.sin_addr, hp->h_length);
  server.sin_port = htons(atoi(argv[2]));

  if (connect(sock, (struct sockaddr *) &server, sizeof(server)) < 0) {
    perror("connecting stream socket");
    exit(1);
  }
  if (write(sock, "HELP\n", sizeof("HELP\n")) < 0) {
    perror("writing on stream socket");
  }
  {
    char buf[1024];
    int n_read;
#include <unistd.h>
#include <fcntl.h>
/*     fcntl(sock, F_SETFL, O_NONBLOCK); */
    n_read = read(sock, buf, 1024);
    printf("%d, %s\n", n_read, buf);
  }
  shutdown(sock, 2);
  return 0;
}
