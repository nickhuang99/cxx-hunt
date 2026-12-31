#include <string>
int f(int x);
int main(){
  int a[3];
  a[5] = 1;                  // warning: out of bounds (lint)
  int b = 1 / 0;
  std::string s = 1;         // no matching ctor
  return f();                // too few args
}
