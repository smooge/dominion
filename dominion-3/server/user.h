/* the user data structure */
#define NAME_LEN 1000		/* max lengths for name-like strings */
struct s_user {
  char nation_name[NAME_LEN];
  int is_auth;
  char client_info[NAME_LEN];
  char login_time[NAME_LEN];
  char logout_time[NAME_LEN];
};

typedef struct s_user Suser;

extern Suser this_user;
