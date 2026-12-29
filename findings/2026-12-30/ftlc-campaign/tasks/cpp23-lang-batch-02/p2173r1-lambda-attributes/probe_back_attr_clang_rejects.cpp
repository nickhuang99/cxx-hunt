auto c = [](int x) [[nodiscard]] { return x; };
int main(){ return c(2)==2?0:1; }
