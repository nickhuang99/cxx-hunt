int main(){ auto f = []<class T>() requires (sizeof(T)>0) { return 1; }; return f<int>(); }
