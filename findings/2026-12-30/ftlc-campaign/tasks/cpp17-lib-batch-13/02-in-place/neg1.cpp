// neg1: in_place_index_t<1> on optional (only in_place_t exists for optional)
#include <optional>
int main(){ std::optional<int> o(std::in_place_index<0>, 1); return *o; }
