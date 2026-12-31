#include <chrono>
#include <cstdio>
#include <string>
int main(){ std::chrono::time_zone_link l{"a", "b"};
  std::chrono::time_zone_link m{"a", "b"};
  std::printf("%d %d\n", (int)(l==m), (int)(l.name()=="a")); }
