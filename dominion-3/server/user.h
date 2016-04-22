/* the user data structure */

#include "base.h"

struct s_user {
  char nation_name[NAMELEN];
  int is_auth;
  char client_info[NAMELEN];
  char login_time[NAMELEN];
  char logout_time[NAMELEN];
};

typedef struct s_user Suser;

extern Suser this_user;
