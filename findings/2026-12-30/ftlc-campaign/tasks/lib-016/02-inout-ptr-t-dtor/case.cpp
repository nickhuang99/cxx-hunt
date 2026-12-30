#include <memory>
#include <cstdio>
static void realloc_int(int** pp){
  int* np = new int(42);
  delete *pp;
  *pp = np;
}
int main(){
  std::unique_ptr<int> up(new int(1));
  { realloc_int(std::inout_ptr(up)); }
  printf("%d %d\n", (int)(up != nullptr), *up);
  int* raw = new int(3);
  { auto t = std::inout_ptr(raw); int** p = static_cast<int**>(t); delete *p; *p = new int(13); }
  printf("%d\n", *raw);
  delete raw;
  std::unique_ptr<int> u2(new int(8));
  { auto t = std::inout_ptr(u2); void** p = static_cast<void**>(t); delete static_cast<int*>(*p); *p = new int(55); }
  printf("%d\n", *u2);
}
