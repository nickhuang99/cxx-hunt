#include <string>
#include <cstdio>
int main(){ std::string a = "abc", b = "abd";
  printf("%d %d %d %d\n", (int)(a==a), (int)(a!=b), (int)(a<b), (int)((a<=>b) < 0)); }
