int main(){ int x=1; auto f = [x](int y = x){ return y; }; return f(); }
