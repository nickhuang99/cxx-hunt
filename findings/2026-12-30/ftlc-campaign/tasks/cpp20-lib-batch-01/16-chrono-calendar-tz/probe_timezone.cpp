#include <chrono>
#include <cstdio>
#include <string>
int main() {
  auto z = std::chrono::locate_zone("Asia/Shanghai");
  std::chrono::zoned_time zt{z, std::chrono::sys_seconds{std::chrono::seconds(0)}};
  auto secs = std::chrono::time_point_cast<std::chrono::seconds>(zt.get_local_time()).time_since_epoch().count();
  printf("zone=%s local_secs=%lld\n", std::string(z->name()).c_str(), (long long)secs);
  return 0;
}
