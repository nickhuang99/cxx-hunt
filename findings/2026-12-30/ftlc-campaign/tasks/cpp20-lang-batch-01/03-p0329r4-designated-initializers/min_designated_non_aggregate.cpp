// minimal repro: designated initializer for a non-aggregate — ill-formed per [dcl.init.aggr]
struct NA { private: int x; public: int y; };
int main() { NA n{ .y = 1 }; return n.y; }
