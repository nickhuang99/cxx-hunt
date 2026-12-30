// N2235 negative (NDR case): a constexpr function that can never be a constant
// expression is ill-formed, no diagnostic required ([dcl.constexpr]/5).
int g = 3;
constexpr int bad(){ return g; }
int main(){ return bad(); }
