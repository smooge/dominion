#! /bin/sh

## this file is *only* for developers -- when you check this software
## package out from CVS you need to run ./autogen.sh before you can
## run ./configure

autoheader
aclocal
automake -a
autoconf
