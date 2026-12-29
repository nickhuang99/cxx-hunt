// P2615R1: an exported declaration need not introduce a name (DR against C++20).
// Module interface unit — compile with -c (modules); compiled per SANDBOX.md.
export module p2615;
export int answer() { return 42; }
export {}                      // empty export block: well-formed since P2615R1
export static_assert(true);    // exported static_assert: well-formed since P2615R1
export ;                       // exported empty declaration: well-formed since P2615R1
namespace n {}
export namespace n {}          // exporting a namespace with members: OK
export using namespace n;      // exported using-directive: OK
