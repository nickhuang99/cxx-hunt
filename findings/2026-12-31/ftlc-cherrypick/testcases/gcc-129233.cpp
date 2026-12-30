
module;

#include "fwd_contracts.hpp"

export module m;

export template <typename T>
T checked_inc(T x) {
    contract_assert(x >= 0);
    return x + 1;
}

