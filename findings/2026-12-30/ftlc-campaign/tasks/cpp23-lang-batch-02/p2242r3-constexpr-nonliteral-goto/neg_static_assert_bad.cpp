constexpr int f(int x){ if(x) goto out; return 1; out: return 2; }
static_assert(f(1)==99);   // gcc/clang: non-constant condition; ftlc: warning only, accepts
int main(){ return 0; }
