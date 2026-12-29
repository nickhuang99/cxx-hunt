template<class... T> int sum(T... t){ return (... + t); }
int main(){ return sum(); }
