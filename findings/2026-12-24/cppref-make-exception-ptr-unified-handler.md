# make_exception_ptr — 2nd example replaced with the "unified error handler" workflow (revid 192629)

Operator's point: the real reason make_exception_ptr exists is the pain of the catch clause —
the exception object is a `const&` whose lifetime ends with the handler, so it cannot be
handed to a project-wide handler. `std::exception_ptr` is the storable/passable handle, and
it also lets legacy code that throws non-class types (e.g. `int`) go through the same handler.

New 2nd example:
- `report_error(std::exception_ptr ep, const char* origin)` — one handler for the project,
  `rethrow_exception` + catches: `const std::exception&`, `int`, `...`
- three modules: legacy `divide(1,0)` throws `int 42`; library `throw std::runtime_error(...)`;
  `make_exception_ptr(std::out_of_range(...))` for a stored error
- errors collected in `std::vector<std::exception_ptr>` and forwarded to report_error
- output:
```
[main] error code 42
[main] file not found
[main] index 10 out of range
```
Verified identical on GCC 11.4/16.2, Clang 14/17 (-std=c++17 -O2 -Wall -Wextra -pedantic).
Description line carries the rationale: "A catch handler's exception object cannot outlive
the handler, so the handle that can be stored and passed is std::exception_ptr."
