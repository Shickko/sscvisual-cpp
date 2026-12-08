#ifndef INTERNAL_H_COMP_STEAMCURL
#define INTERNAL_H_COMP_STEAMCURL
#define FETCH_OK (200)
#include <string>
#include <vector>
#include <ctime>

namespace internal::components::steamcurl {
  struct player_summaries {
    std::string steamid;
    std::string primaryclanid;
    std::string loccountrycode;
    std::string personaname;
    std::string avatarfull;
    int    communityvisibilitystate { 0 };
    int    personastate { 0 };
    time_t lastlogoff { 0 };
    time_t timecreated { 0 };
  };
  struct player_friend {
    std::string steamid;
    std::string relationship;
    long friend_since { 0 };
  };
  typedef std::vector<player_summaries>
    player_summaries_list;
  typedef std::vector<player_friend>
    player_friend_list;
  class steamcli_t {
    private:
      std::string authkey_;
      std::string authid_;
    public:
      // [[Constructors
      steamcli_t();
      steamcli_t(std::string authkey, std::string authid);
      // [[Access
      void set_authkey(std::string authkey);
      void set_authid (std::string authid);
      void set(std::string authkey, std::string authid);
      std::string get_authkey();
      std::string get_authid();
      // [[Methods
      player_summaries      get_player_summaries(const char* steamid);
      player_summaries_list get_player_summaries_list(const char* steamids);
      player_friend_list    get_player_friend_list(const char* steamid);
  };
}
#endif
