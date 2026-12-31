#include <new>
#include <cstdio>
int main(){ void* p = ::operator new(16); int* q = static_cast<int*>(p); *q = 5;
  int* arr = new int[3]; arr[2] = 6;
  std::printf("%d %d %d\n", *q, arr[2], (int)(p!=nullptr));
  ::operator delete(p); delete[] arr; }
