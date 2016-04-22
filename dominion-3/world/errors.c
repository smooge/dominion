#include <stdio.h>

void cleanup()
{
  /* FIXME: should do cleanup operations here */
}

void clean_exit(int error_code)
{
  cleanup();
  exit(error_code);
}

/* If we can't allocate any more memory, then tell the user that's the
   case, and then die quietly, rather than the horrible death not
   checking mallocs would cause.  */
void mem_error()
{
  fprintf(stderr,"Error: Couldn't allocate requested memory");
  clean_exit(2);
  exit(1);
}     
