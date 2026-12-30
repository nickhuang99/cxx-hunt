#include <fstream>
#include <cstdio>
int main(){
  { std::ofstream o("nh_test.txt"); o << "hello"; }
  std::ifstream f("nh_test.txt");
  auto h = f.native_handle();
  std::printf("ifstream_handle_nonneg=%d\n", (int)(h >= 0));
  std::ofstream o2("nh_test2.txt");
  auto h2 = o2.native_handle();
  std::printf("ofstream_handle_nonneg=%d\n", (int)(h2 >= 0));
}
