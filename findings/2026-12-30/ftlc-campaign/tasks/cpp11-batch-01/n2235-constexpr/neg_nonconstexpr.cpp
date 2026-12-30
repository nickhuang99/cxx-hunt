// N2235 negative: a constexpr variable must be initialized by a constant expression
int g = 3;
constexpr int bad = g;   // error: g is not a constant expression
int main(){ return bad; }
