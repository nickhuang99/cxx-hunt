// string/multibyte/mbrtoc16 — UTF-8 -> UTF-16 (surrogate pair for U+20AC is BMP; U+1F600 is a pair)
#include <cuchar>
#include <cstdio>
#include <cstring>
static int conv(const char* src, char16_t* out){
  std::mbstate_t st={}; const char* p=src; size_t n=std::strlen(src); int k=0;
  while(n>0){
    size_t r=std::mbrtoc16(out+k,p,n,&st);
    if(r==(size_t)-1||r==(size_t)-2) return -1;
    if(r==(size_t)-3){ k++; continue; }
    if(r==0){ out[k++]=0; break; }
    p+=r; n-=r; k++;
  }
  return k;
}
int main(){
  char16_t o[8]={0};
  int k=conv("A\xE2\x82\xAC",o);
  std::printf("k=%d u0=%04X u1=%04x\n", k, (unsigned)o[0], (unsigned)o[1]);
  char16_t o2[8]={0};
  int k2=conv("\xF0\x9F\x98\x80",o2);
  std::printf("k2=%d hi=%04x lo=%04x\n", k2, (unsigned)o2[0], (unsigned)o2[1]);
  return 0;
}
