// P2437R1: #warning is a standard preprocessor directive since C++23
#warning "P2437R1: this is a standard #warning diagnostic"
#define STR(x) #x
#define XSTR(x) STR(x)
int main() {
  int v = 0;
#if defined(__cplusplus) && __cplusplus >= 202302L
  v = 1;
#endif
  return v == 1 ? 0 : 1;
}
