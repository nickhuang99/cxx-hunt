// probe: 非 UTC zone (文档化限制: ftlc "does not support time zones other than UTC")
#include <chrono>
#include <cstdio>
#include <string>
using namespace std::chrono;
int main(){
  try {
    const time_zone* z = locate_zone("America/New_York");
    auto si = z->get_info(sys_days{2024y/July/1d});
    printf("name=%s off=%lld abbrev=%s\n", std::string(z->name()).c_str(), (long long)si.offset.count(), si.abbrev.c_str());
  } catch (const std::exception& e) { printf("exc=%s\n", e.what()); }
  return 0;
}
