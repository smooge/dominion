/* cur_stuff.h - various definitions for the curses interface */

#ifndef _CUR_STUFF_H
#define _CUR_STUFF_H

/* Copyright (C) 1990-2014 Free Software Foundation, Inc.
   this file is part of dominion
   Please see top level file COPYRIGHT for copyright and license details. */

#include <config.h>
#include "dominion.h"

/* account here for some curses non-portability.  Note that if the system
 * has "cbreak" as a macro, the HAVE_CBREAK might not be set, so I also
 * use the defined(cbreak) in here:
 */
#if !defined(HAVE_CBREAK) && !defined(cbreak)
# define cbreak() crmode()
# define nocbreak nocrmode()
#endif /* !HAVE_CBREAK && !cbreak */

/* the sector display window originally goes at these locations */
#define SECTW_SIZE_X 24
#define SECTW_SIZE_Y 8
#define ARMYW_SIZE_X 25
#define ARMYW_SIZE_Y 10
#define SECTW_X (COLS - 1 - SECTW_SIZE_X)
#define SECTW_Y (LINES - SECTW_SIZE_Y - 2)
#define ARMYW_X (COLS - ARMYW_SIZE_X)
#define ARMYW_Y (SECTW_Y - ARMYW_SIZE_Y - 2)

Pt drag_cursor();
#define DRAG_ABS 0
#define DRAG_REL 1

  /* two macros that help us center the map around a user's
     "user.center" point, rather than with absolute coordinates
   */
#define xoff() (user.center.x-(COLS-2)/4)
#define xoff_compact() (user.center.x-(COLS-2)/2) /* for compact map */
#define yoff() (user.center.y-(LINES-2)/2)

#endif /* _CUR_STUFF_H */
