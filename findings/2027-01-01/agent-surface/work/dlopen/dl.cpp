#include <cstdio>
#include <dlfcn.h>
#include <string>
int main(int argc, char** argv){
  const char* lib = argc > 1 ? argv[1] : "libm.so.6";
  void* h = dlopen(lib, RTLD_NOW);
  if (!h) { std::printf("dlopen failed: %s\n", dlerror()); return 1; }
  std::printf("dlopen %s ok at %p\n", lib, h);
  auto cosf = (double(*)(double))dlsym(h, "cos");
  if (!cosf) { std::printf("dlsym cos failed: %s\n", dlerror()); return 1; }
  std::printf("cos(0.0) = %.3f\n", cosf(0.0));
  dlclose(h);
  return 0;
}
