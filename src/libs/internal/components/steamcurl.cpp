#define CPPHTTPLIB_OPENSSL_SUPPORT
#include <components/steamcurl.h>
#include <nlohmann/json.hpp>
#include <httplib.h>
#include <string>

using namespace internal::components::steamcurl;
using json = nlohmann::json;

static std::string SteamAPIbase_url = "https://api.steampowered.com";
static void avatar_write(std::string url, std::string path) {
  size_t pos_slash = url.find('/', 
    ( url.find("://") != std::string::npos ) 
    ? url.find("://") + 3
    : 0);
  std::string host = (pos_slash != std::string::npos) ? url.substr(0, pos_slash) : url;
  std::string tar  = (pos_slash != std::string::npos) ? url.substr(pos_slash)    : std::string("/");
  httplib::Client cli(host);
  cli.set_follow_location(true);

  auto res = cli.Get(tar);
  if (res && res->status == FETCH_OK) {
    std::ofstream outf(path, std::ios::binary);
    if (outf.is_open()) {
      outf.write(res->body.data(), res->body.size());
      outf.close();
    }
  }
}

static json fetch(std::string host, std::string end) {
  httplib::Client cli(host); cli.set_max_timeout(1200);
  json dt  = json::object();
  auto res = cli.Get(end);

  if (!res) { std::cout << "[[ERR fetch failure: bad internet" << std::endl; }
  else if (res->status == FETCH_OK) {
    dt = json::parse(res->body, nullptr, false);
    if (dt.is_discarded()) {
      std::cout << "[[ERR fetch failure: json parse failed" << std::endl;
      return json::object();
    }
  } 
  else { std::cout << "[[ERR fetch failure: " << res->status << std::endl; }

  return dt;
}

static std::string vanity2steamid(steamcli_t* cli, const char* vanity) {
  if (cli == nullptr || vanity == nullptr) { return {}; }
  std::string end = std::format(
    "/ISteamUser/ResolveVanityURL/v0001/?key={}&vanityurl={}",
    cli->get_authkey(), vanity
  );
  json j = fetch(SteamAPIbase_url, end);
  if (!j.contains("response")) { return {}; }
  if (!j["response"].is_object() || !j["response"].contains("success")) { return {}; }
  if (j["response"]["success"].get<int>() == 1 && j["response"].contains("steamid")) 
  { return j["response"]["steamid"].get<std::string>(); }
  return {};
}
static std::string steamid_check(steamcli_t* cli, const char* id) {
  if (cli == nullptr || id == nullptr) { return {}; }
  std::string outstr {};
  char* end = nullptr;
  std::strtoll(id, &end, 10);
  if (end == id || *end != '\0') {
    outstr = vanity2steamid(cli, id);
  } else { outstr = id; }
  return outstr;
}

static player_summaries dump_player_summaries(json& j) {
  player_summaries rs {};
  if (!j.is_object() || j.empty()) {
    rs.communityvisibilitystate = -1;
    return rs;
  }
  rs.communityvisibilitystate = j.value("communityvisibilitystate", -1);
  if (rs.communityvisibilitystate == 3) {
    rs.steamid       = j.value("steamid", std::string(""));
    rs.personastate  = j.value("personastate", -1);
    rs.lastlogoff     = j.value("lastlogoff", static_cast<time_t>(-1));
    rs.timecreated    = j.value("timecreated", static_cast<time_t>(-1));
    rs.primaryclanid  = j.value("primaryclanid", std::string(""));
    rs.loccountrycode = j.value("loccountrycode", std::string(""));
    rs.personaname    = j.value("personaname", std::string(""));
    rs.avatarfull     = j.value("avatarfull", std::string(""));
    if (!rs.avatarfull.empty()) {
      avatar_write(rs.avatarfull,
        std::format(".cache/{}.jpg", rs.steamid)
      );
    }
  }
  return rs;
}

static player_friend dump_player_friend(json& j) {
  player_friend rs {};
  if (j.is_object() && !j.empty()) {
    rs.steamid       = j.value("steamid", std::string(""));
    rs.relationship  = j.value("relationship", std::string(""));
    rs.friend_since  = j.value("friend_since", -1L);
  }
  return rs;
}

// [[steamcli_t
steamcli_t::steamcli_t()
  : authkey_(), authid_() {}
steamcli_t::steamcli_t(std::string authkey, std::string authid)
  : authkey_(authkey), authid_(authid) {}

void steamcli_t::set_authkey(std::string authkey)
{ authkey_ = authkey; }
void steamcli_t::set_authid (std::string authid)
{ authid_  = authid; }
void steamcli_t::set(std::string authkey, std::string authid)
{ authkey_ = authkey; authid_ = authid; }
std::string steamcli_t::get_authkey()
{ return authkey_; }
std::string steamcli_t::get_authid ()
{ return authid_; }

player_summaries steamcli_t::get_player_summaries(const char* steamid) {
  std::string id  = steamid_check(this, steamid);
  std::string end = std::format(
    "/ISteamUser/GetPlayerSummaries/v0002/?key={}&steamids={}",
    authkey_, id.c_str()
  );
  json j = fetch(SteamAPIbase_url, end);
  json f = json::object();
  if (j.contains("response") 
    &&  j["response"].contains("players")
    &&  j["response"]["players"].is_array()
    && !j["response"]["players"].empty())
  { f = j["response"]["players"][0]; }
  return dump_player_summaries(f);
}

player_summaries_list steamcli_t::get_player_summaries_list(const char* steamids) {
  player_summaries_list rs {};
  std::string input(steamids ? steamids : "");
  std::string ids, token;
  size_t count { 0 };
  auto flush_id = [&]() {
    if (token.empty()) { return; }
    std::string id = steamid_check(this, token.c_str());
    if (!id.empty()) {
      if (!ids.empty()) { ids += ','; }
      ids += id;
    }
    token.clear();
  };
  for (char ch : input) {
    if (count > 100) { break; }
    if (ch == ' ' || ch == ',' || ch == ';') {
      count++;
      flush_id();
    } else {
      token.push_back(ch);
    }
  }
  flush_id();

  if (ids.empty()) { return rs; }
  std::string end = std::format(
    "/ISteamUser/GetPlayerSummaries/v0002/?key={}&steamids={}",
    authkey_, ids.c_str()
  );
  json j = fetch(SteamAPIbase_url, end);
  json players = json::array();
  if (j.contains("response") && j["response"].contains("players"))
  { players = j["response"]["players"]; }
  for (size_t i = 0; i < players.size(); i++) {
    std::cout << std::format("[[SSCVDebug >> fetching user - {}/{}\n", i + 1, players.size());
    rs.push_back(dump_player_summaries(players[i]));
  }
  return rs;
}

player_friend_list steamcli_t::get_player_friend_list(const char* steamid) {
  player_friend_list rs {}; 
  std::string id  = steamid_check(this, steamid);
  std::string end = std::format(
    "/ISteamUser/GetFriendList/v0001/?key={}&steamid={}",
    authkey_, id.c_str()
  );
  json j = fetch(SteamAPIbase_url, end);
  json friends = json::array();
  if (j.contains("friendslist") && j["friendslist"].contains("friends")) 
  { friends = j["friendslist"]["friends"]; }
  if (friends.size() <= 0) { return rs; }
  for (size_t i = 0; i < friends.size(); i++) {
    std::cout << std::format("[[SSCVDebug >> fetching user - {}/{}\n", i + 1, friends.size());
    rs.push_back(dump_player_friend(friends[i]));
  }
  return rs;
}
