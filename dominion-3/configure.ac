dnl Process this file with autoconf to produce a configure script.
AC_INIT(comm/comm.c)
AM_INIT_AUTOMAKE(dominion, 2.99+)

dnl things required by automake
AC_ARG_PROGRAM
AC_PROG_MAKE_SET
AM_PROG_INSTALL

dnl PACKAGE=dominion
dnl AC_SUBST(PACKAGE)

dnl VERSION=3.0a-interim
dnl AC_SUBST(VERSION)

dnl Checks for programs.
AC_PROG_CC
AC_PROG_MAKE_SET
AC_PROG_RANLIB

dnl Checks for libraries.
AC_CHECK_LIB(socket, main)
AC_CHECK_LIB(opt, main)

dnl Checks for header files.

dnl Checks for typedefs, structures, and compiler characteristics.

AC_OUTPUT(comm/Makefile world/Makefile server/Makefile clientlib/Makefile makeworld/Makefile addnation/Makefile include/Makefile python-client/Makefile doc/Makefile Makefile)
