#include <string>
#include <cstdio>
int main(){
  std::printf("[%s]\n", std::to_string(0.1).c_str());
  std::printf("[%s]\n", std::to_string(0.1f).c_str());
  std::printf("[%s]\n", std::to_string(3.0).c_str());
  std::printf("[%s]\n", std::to_string(1e20).c_str());
  std::printf("[%s]\n", std::to_string(123456789u).c_str());
  std::wstring w = std::to_wstring(2.5);
  std::printf("wlen=%d\n", (int)w.size());
}
