// probe: zone 名与异常文本 (实现自由: UTC 是 to Etc/UTC 的 link, [time.zone.db.tzdb])
#include <chrono>
#include <cstdio>
#include <string>
using namespace std::chrono;
int main(){
  printf("name=%s\n", std::string(locate_zone("UTC")->name()).c_str());
  try { (void)locate_zone("Not/A_Zone"); } catch (const std::exception& e) { printf("exc=%s\n", e.what()); }
  return 0;
}
