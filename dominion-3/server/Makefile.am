bin_PROGRAMS = dserver

dserver_SOURCES = server.c parselib.c

noinst_HEADERS = user.h

LDADD = ../comm/libcomm.a ../world/libworld.a
dserver_DEPENDENCIES = ../comm/libcomm.a ../world/libworld.a

INCLUDES = -I$(srcdir)/../comm -I$(srcdir)/../world -I$(srcdir)/../include
