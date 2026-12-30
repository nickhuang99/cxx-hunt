#include <cstdio>
struct T { int id; const char* tag; T(int i, const char* t):id(i),tag(t){ printf("ctor %d %s\n", id, tag); } ~T(){ printf("dtor %d %s\n", id, tag); } };
thread_local T t(1, "main");
int main(){
  printf("main sees %d %s\n", t.id, t.tag);
  return 0;
}
