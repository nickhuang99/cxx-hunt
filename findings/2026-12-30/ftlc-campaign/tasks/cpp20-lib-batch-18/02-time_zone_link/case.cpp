// time_zone_link (C++20, P0355R7) — 来自 tzdb 的常量别名对象：name/target/==/<=>
// cppreference /mnt/sda3/diabloforum/cpp-20250209/en/cpp/chrono/time_zone_link.html
// ISO [time.zone.link]
#include <chrono>
#include <cstdio>
#include <string>
using namespace std::chrono;
int main(){
  // time_zone_link 只能由库构造（tzdb 初始化时），用户只拿 const 引用
  const auto& db = get_tzdb();
  printf("links=%zu|", db.links.size());
  bool any_self = true, any_cmp = true, any_nonempty = true;
  for (const time_zone_link& l : db.links) {
    if (l.name().empty() || l.target().empty()) any_nonempty = false;
    if (!(l == l)) any_self = false;
    if (!((l <=> l) == 0)) any_cmp = false;
  }
  printf("nonempty=%d self=%d cmp=%d|", (int)any_nonempty, (int)any_self, (int)any_cmp);
  // 找一条 link 打印 name->target（name()/target() 返回 string_view；先转 string 再 c_str）
  if (!db.links.empty()) {
    const time_zone_link& l = db.links.front();
    std::string n(l.name()), t(l.target());
    printf("first=%s->%s|", n.c_str(), t.c_str());
  }
  return 0;
}
