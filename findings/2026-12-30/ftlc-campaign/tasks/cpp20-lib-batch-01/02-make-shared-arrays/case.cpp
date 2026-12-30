#include <memory>
#include <string>
#include <cstdio>
int main() {
  auto a = std::make_shared<int[]>(4);
  for (int i = 0; i < 4; ++i) a[i] = i + 1;
  printf("a=%d,%d,%d,%d sizeof=%zu\n", a[0], a[1], a[2], a[3], sizeof(a));
  auto b = std::make_shared<double[3]>(2.5);
  printf("b=%.1f,%.1f,%.1f\n", b[0], b[1], b[2]);
  auto s = std::make_shared<std::string[2]>();
  s[0] = "hi"; s[1] = "yo";
  printf("s=%s,%s use=%ld ptr=%d\n", s[0].c_str(), s[1].c_str(), s.use_count(), (int)(s.get() != nullptr));
  return 0;
}
