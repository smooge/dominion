#include <stdio.h>
#include <stdarg.h>
#include <unistd.h>
#include <sys/socket.h>

#include "dom_net.h"

#define MAX_SOCK_PRINT_LEN 1024

/* sock_print() -- basically does a printf to a socket, but the format
   string is very restrictive: it must have just a sequence of the
   characters s, f, d, c */
void sock_print(int sock, char *fmt, ...)
{
  va_list ap;
  int d;
  double f;
  char c, *s;
  char buf[MAX_SOCK_PRINT_LEN];

  va_start(ap, fmt);
  while (*fmt) {
    switch (*fmt++) {
    case 's':
      s = va_arg(ap, char *);
      sprintf(buf, "%s", s);
      break;
    case 'f':
      f = va_arg(ap, double);
      sprintf(buf, "%f", f);
      break;
    case 'd':
      d = va_arg(ap, int);
      sprintf(buf, "%d", d);
      break;
    case 'c':
      c = va_arg(ap, char);
      sprintf(buf, "%c", c);
      break;
    default:
      fprintf(stderr, "sock_print: unknown format character %c\n", *(fmt-1));
      va_end(ap);
      return;
      break;
    }
    write(sock, buf, strlen(buf));
  }
  va_end(ap);
}

/* sock_print_str() -- simple printing of a string to a socket */
void sock_print_str(int sock, char *str)
{
  write(sock, str, strlen(str));
}

/* sock_newline() -- sends a newline over the socket connection */
void sock_newline(int sock)
{
  write(sock, "\n", strlen("\n"));
}
