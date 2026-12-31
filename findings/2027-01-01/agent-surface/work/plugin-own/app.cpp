#include <cstdio>
#include <string_view>
__import("app.ini");
int main(){
  std::printf("%.*s top=%ld rate=%.2f verbose=%d level=%.*s\n", (int)ini_global::name.size(), ini_global::name.data(), ini_global::top, ini_global::rate, (int)ini_global::verbose, (int)ini_global::level.size(), ini_global::level.data());
  std::printf("max_bytes=%ld ports=%zu:%ld,%ld,%ld tags=%zu:%.*s\n", ini_limits::max_bytes, sizeof(ini_limits::ports)/sizeof(long), ini_limits::ports[0], ini_limits::ports[1], ini_limits::ports[2], sizeof(ini_limits::tags)/sizeof(std::string_view), (int)ini_limits::tags[1].size(), ini_limits::tags[1].data());
  return 0;
}
