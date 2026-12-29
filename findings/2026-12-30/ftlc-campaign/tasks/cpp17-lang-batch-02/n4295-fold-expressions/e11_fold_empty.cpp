template <class... T> auto s(T... t) { return (t + ...); }  // empty unary fold: ill-formed (only && || , allowed)
int main(){ return s(); }
