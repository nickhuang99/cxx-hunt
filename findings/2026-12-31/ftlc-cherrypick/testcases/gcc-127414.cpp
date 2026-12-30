#include <contracts>

int live = 0;

struct Counted {
    Counted () { ++live; }
    Counted (const Counted &) { ++live; }
    ~Counted () { --live; }
};

struct E { };

void handle_contract_violation (const std::contracts::contract_violation &)
{
    throw E { };
}

Counted f (const int n) post (r : n > 100)
{
    // NRVO
    Counted result;
    return result;
}

Counted g (const int n) post (r : n > 100)
{
    // normal return (RVO)
    return Counted {};
}

int main ()
{
    try { f (1); } catch (E &) { }
    try { g (1); } catch (E &) { }
    return live;                 // 0 expected; 2 as it stands
}
