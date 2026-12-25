#pragma once
#include <algorithm>
#include <cstdint>
#include <stdexcept>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>
namespace funnel_lab {
struct Event { std::string user, name; std::int64_t utc_seconds; };
struct Step { std::string name; std::size_t users; double from_first; double from_previous; bool has_from_first; bool has_from_previous; };
struct Report { std::size_t users; std::vector<Step> steps; };
inline Report analyze(const std::vector<Event>& events,const std::vector<std::string>& stages) {
 if(stages.empty()) throw std::invalid_argument("stages must not be empty");
 std::unordered_set<std::string> unique;
 for(const auto& s:stages) if(s.empty()||!unique.insert(s).second) throw std::invalid_argument("stages must be nonempty and unique");
 std::unordered_map<std::string,std::vector<Event>> users;
 for(const auto& e:events) { if(e.user.empty()||e.name.empty()) throw std::invalid_argument("event user and name required"); users[e.user].push_back(e); }
 std::vector<std::size_t> reached(stages.size(),0);
 for(auto& entry:users) {
  auto& timeline=entry.second;
  std::stable_sort(timeline.begin(),timeline.end(),[](const Event&a,const Event&b){return a.utc_seconds<b.utc_seconds;});
  std::size_t stage=0;
  for(const auto& e:timeline) if(stage<stages.size()&&e.name==stages[stage]) { ++reached[stage]; ++stage; }
 }
 Report out; out.users=users.size();
 for(std::size_t i=0;i<stages.size();++i) {
  Step s; s.name=stages[i]; s.users=reached[i]; s.has_from_first=reached[0]!=0;
  s.from_first=s.has_from_first?static_cast<double>(reached[i])/reached[0]:0.0;
  s.has_from_previous=(i==0?reached[0]!=0:reached[i-1]!=0);
  s.from_previous=s.has_from_previous?static_cast<double>(reached[i])/(i?reached[i-1]:reached[0]):0.0;
  out.steps.push_back(s);
 }
 return out;
}
}
