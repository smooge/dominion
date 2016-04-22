#ifndef _DOM_NET_H
#define _DOM_NET_H

#define DOMINION_DEFAULT_PORT 4430

extern int main_socket;

void sock_print(int sock, char *fmt, ...);
void sock_print_str(int sock, char *str);
void sock_newline(int sock);

#endif /* _DOM_NET_H */
