// P2417R2 constexpr std::bitset
#include <bitset>
#include <cstdio>
constexpr std::bitset<8> mk(){ std::bitset<8> b; b.set(2); b.set(5); return b; }
static_assert(mk().test(2) && !mk().test(0));
static_assert(mk().count() == 2);
static_assert(mk().flip(2).none() == false);
static_assert((mk() << 1).test(3));
static_assert(mk().to_ulong() == 0b00100100);
int main(){ constexpr auto b = mk(); printf("count=%zu ulong=%lu\n", b.count(), b.to_ulong()); return 0; }
