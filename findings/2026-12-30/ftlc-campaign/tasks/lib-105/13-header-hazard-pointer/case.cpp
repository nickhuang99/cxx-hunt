#include <hazard_pointer>
int main(){ auto& hp = std::hazard_pointer::make(); (void)hp; }
