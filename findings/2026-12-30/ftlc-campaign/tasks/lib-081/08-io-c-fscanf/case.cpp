// io/c/fscanf — std::scanf / fscanf / sscanf (C++11 [cstdio])
#include <cstdio>
#include <cstring>
int main(){
  int a=0; char w[16]={0}; double d=0;
  int n=std::sscanf("42 hello 2.5","%d %15s %lf",&a,w,&d);
  std::printf("sscanf n=%d a=%d w=%s d=%g\n", n, a, w, d);
  std::FILE* f=std::tmpfile();
  std::fprintf(f,"7 world\n"); std::rewind(f);
  int b=0; char u[16]={0}; int m=std::fscanf(f,"%d %15s",&b,u);
  std::printf("fscanf m=%d b=%d u=%s\n", m, b, u);
  std::fclose(f);
  int bad=std::sscanf("abc","%d",&a);
  std::printf("bad=%d eof=%d\n", bad, std::sscanf("","%d",&a));
  return 0;
}
