# SSCV Internal Doc
## `<components/steamcurl.h>`
```cpp
/* -- <internal::components::steamcurl::steamcli_t> -- */
/* constructor */
steamcli_t();   // empty client holder
steamcli_t(std::string authkey, std::string authid);

/* methods */
// usrdata
player_summaries      get_player_summaries(const char* steamid);        // acquire specified player's usersummaries by uid / vanityurl
player_summaries_list get_player_summaries_list(const char* steamids);  // acquire list of players' usersummaries by uid / vanity
                                                                        // list size [1, 99], allowed delimiter: ';' / ','
player_friend_list    get_player_friend_list(const char* steamid);      // acquire specified player's friends' 
// get-set
void        set(std::string authkey, std::string authid);
void        set_auth_key(std::string authkey);
void        set_auth_id (std::string authid);
std::string get_authkey();  // -> authkey_
std::string get_authid();   // -> authid_

/* -- <internal::components::steamcurl::player_summaries> -- */
struct player_summaries {
    /* implementations */
    // reference to https://api.steampowered.com
};

/* -- <internal::components::steamcurl::player_friend> -- */
struct player_friend {
    /* implementations */
    // reference to https://api.steampowered.com
};

/* -- <internal::components::steamcurl::player_summaries_list> -- */
typedef std::vector<player_summaries> 
  player_summaries_list;
/* -- <internal::components::steamdt_player_friends> -- */
typedef std::vector<player_friend>    
  player_friend_list;

/* -- <macros> -- */
#define INTERNAL_H_COMP_STEAMCURL 
#define FETCH_OK (200)
```

