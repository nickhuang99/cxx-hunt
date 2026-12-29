template <class... T> auto bad(T... t) { return (t && ... || t); }   // mixed operators: ill-formed
int main(){ return bad(true); }
