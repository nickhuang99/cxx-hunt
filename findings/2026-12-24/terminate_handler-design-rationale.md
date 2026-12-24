# set_terminate design rationale (Koenig & Stroustrup 1990) + measured handler outcomes

Correction: std::terminate() itself does NOT call abort; [terminate]/1 "Effects: Calls a
terminate_handler function." and [terminate.handler]/3 "Default behavior: the implementation's
default terminate_handler calls abort()." After set_terminate(h), h is called.

Original design doc: Koenig & Stroustrup, "Exception Handling for C++" (USENIX 1990),
Appendix G "terminate() and unexpected()" https://stroustrup.com/except89.pdf :
  "The terminate() function executes the last function given as an argument to set_terminate():
   PFV set_terminate(PFV); The previous function given to set_terminate() will be the return value.
   This enables users to implement a stack strategy for using terminate() or unexpected()" —
  with the STC (store-and-reset) scoped-handler idiom.
  "By default unexpected() will call terminate() and terminate() will call abort().
   These default are expected to be the correct choice for most users.
   A call of terminate() is assumed not to return to its caller."

Standard: [terminate.handler]/2 Required behavior: "A terminate_handler shall terminate execution of
the program without returning to the caller." (abort is NOT required; returning is UB per
[res.on.functions]/2.2 for handler functions).

Measured GCC 16.2 (11.4/14.4/15.3 same):
- handler calls std::exit(EXIT_FAILURE): rc=1, no core dump.
- handler calls std::abort(): rc=134, core dumped.
- handler returns normally (violation): rc=134 — libstdc++ eh_terminate.cc fallback abort after
  handler(); implementation insurance, not a standard guarantee.

cppreference cpp/error/set_terminate 3rd example handler prints + std::exit(EXIT_FAILURE).
My cpp/error/terminate_handler example (revid 192255) is type-placement only (abort never runs);
offered operator a rewrite: print via current_exception() then std::exit(EXIT_FAILURE).
Reply msgid: gopi-163-hp-3458c4ef2477@163.com
