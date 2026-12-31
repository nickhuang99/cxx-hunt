#include <chrono>
#include <type_traits>
#include <cstdio>
int main(){ using namespace std::chrono;
  using T = std::common_type_t<sys_time<seconds>, sys_time<milliseconds>>;
  printf("%d\n", (int)std::is_same_v<T, sys_time<milliseconds>>); }
