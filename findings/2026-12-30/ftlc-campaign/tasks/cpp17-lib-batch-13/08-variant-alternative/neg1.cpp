// neg1: variant_alternative index out of range is ill-formed
#include <variant>
int main(){ using T = std::variant_alternative_t<5, std::variant<int,double>>; T x{}; (void)x; return 0; }
