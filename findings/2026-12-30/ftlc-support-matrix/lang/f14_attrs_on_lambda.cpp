int main(){ auto f = []() [[nodiscard]] { return 1; }; return f()==1?0:1; }
