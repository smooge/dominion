/* init.c -- initialize the keymap */

/* Copyright (C) 1990-2016 Free Software Foundation, Inc.
   this file is part of dominion
   Please see top level file COPYRIGHT for copyright and license details. */

#include <string.h>

#include "dominion.h"

extern Suser user;
extern void (*keymap[128])();

void init_keymap()		/* assign keys to default functions */
{
  int i;
    /* now list all commands in keymap */
  void null_key(), bad_key(), quit(), up(), down(), right(), left(),
                 upright(), upleft(),jhome(),jpos(),
                 downright(), downleft(), jup(), jdown(), jright(), jleft(),
                 help(), redraw(), windows(), display_menu(), mail(),
                 report_menu(), army_menu(), zoom_sector(), trade_menu(),
                 wizardry_menu(), dump_map(), news(), construct(),
                 transport(), root_edit(), options();

  for (i = 0; i < 128; ++i) {
    keymap[i] = bad_key;
  }
  if (user.id == 0) {
    keymap['E'] = root_edit;
  }
  keymap[' '] = keymap['\n'] = keymap['\r'] = null_key;
  keymap['q'] = keymap['Q'] = quit;
  keymap['?'] = help;
  keymap[''] = redraw;
  keymap['h'] = keymap['4'] = left;
  keymap['l'] = keymap['6'] = right;
  keymap['k'] = keymap['8'] = up;
  keymap['j'] = keymap['2'] = down;
  keymap['u'] = keymap['9'] = upright;
  keymap['y'] = keymap['7'] = upleft;
  keymap['n'] = keymap['3'] = downright;
  keymap['b'] = keymap['1'] = downleft;
  keymap['H'] = jleft;
  keymap['J'] = jdown;
  keymap['K'] = jup;
  keymap['L'] = jright;
  keymap['w'] = windows;
  keymap['d'] = display_menu;
  keymap['r'] = report_menu;
  keymap['a'] = army_menu;
  keymap['Z'] = zoom_sector;
  keymap['m'] = mail;
#ifdef TRADE_BOARD
  keymap['T'] = trade_menu;
#endif /* TRADE_BOARD */
  keymap['W'] = wizardry_menu;
  keymap['F'] = dump_map;
  keymap['N'] = news;
  keymap['C'] = construct;
  keymap['t'] = transport;
  keymap['O'] = options;
  keymap['P'] = jhome;
  keymap['p'] = jpos;
}

/* This just displays the title/intro screen */
void intro(Sworld *wp, Snation *np)
{
  FILE *mail;
  char txt[200];

  sprintf(txt, "mail/mail.%d", np->id);
  mail = fopen(txt, "r");
  strcpy(txt, "Dominion");
  mvprintw((LINES-12)/2, (COLS-strlen(txt))/2, txt);
  sprintf(txt, "Version %s", VERSION);
  mvprintw((LINES-10)/2, (COLS-strlen(txt))/2, txt);
  standout();
  strcpy(txt, "Copyright (c) 1990, Free Software Foundation");
  mvprintw((LINES-6)/2, (COLS-strlen(txt))/2, txt);
  standend();
  sprintf(txt, "Thon %d", wp->turn);
  mvprintw((LINES-2)/2, (COLS-strlen(txt))/2, txt);
  sprintf(txt, "%d nation%c", wp->n_nations, wp->n_nations > 1 ? 's' : ' ');
  mvprintw(LINES/2, (COLS-strlen(txt))/2, txt);
  sprintf(txt, "world size is %d across, %d down", wp->xmax, wp->ymax);
  mvprintw((LINES-2)/2, (COLS-strlen(txt))/2, txt);
  standout();
  if (mail) {
    strcpy(txt, "You have mail!");
    mvprintw((LINES+6)/2, (COLS-strlen(txt))/2, txt);
    fclose(mail);
  }
  strcpy(txt, "Press any key to begin");
  mvprintw((LINES+10)/2, (COLS-strlen(txt))/2, txt);
  standend();
  refresh();
  to_getch();
  clear();
}
