// NEGATIVE: instantiating the generic lambda body for a type without the member.
struct NoSize {};
int main() { auto l = [](auto const& c) { return c.size(); }; return (int)l(NoSize{}); }
