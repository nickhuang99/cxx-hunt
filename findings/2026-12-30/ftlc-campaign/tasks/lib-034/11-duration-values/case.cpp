#include <chrono>
#include <cstdio>
int main(){
  printf("%lld %lld %lld\n", (long long)std::chrono::duration_values<long long>::zero(),
    (long long)std::chrono::duration_values<long long>::max(),
    (long long)std::chrono::duration_values<long long>::min()); }
