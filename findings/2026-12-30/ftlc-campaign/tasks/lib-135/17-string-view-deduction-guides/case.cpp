#include <string_view>
#include <string>
#include <cstdio>
int main(){
  char arr[] = "hello";
  std::basic_string_view sv(arr + 1, 3);
  std::printf("[%s] %d\n", std::string(sv).c_str(), (int)sv.size());
}
