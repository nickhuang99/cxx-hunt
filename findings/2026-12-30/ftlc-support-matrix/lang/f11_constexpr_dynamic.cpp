constexpr int f(){ int* p = new int(5); int r = *p; delete p; return r; }
int main(){ return f()==5?0:1; }
