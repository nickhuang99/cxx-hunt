constexpr int f(int x){ if(x) goto out; return 1; out: return 2; }
static_assert(f(1)==2);
int main(){ return 0; }
