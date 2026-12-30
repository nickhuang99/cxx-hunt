#include <cmath>
#include <cstdio>
#include <cstdint>
#include <cstring>
static int sb(double d){uint64_t u;memcpy(&u,&d,8);return (int)(u>>63);}
int main(){
  volatile double pz=0.0, nz=-0.0;
  printf("fmax(pz,nz)=%d fmax(nz,pz)=%d fmin(pz,nz)=%d fmin(nz,pz)=%d\n",
    sb(std::fmax(pz,nz)), sb(std::fmax(nz,pz)), sb(std::fmin(pz,nz)), sb(std::fmin(nz,pz)));
  return 0;
}
