# Maintainer Cubbi rewrote cpp/error/make_exception_ptr's example (revid 192670, 2026-12-24T00:13:03Z)

Comment: "let's focus more on make_exception_ptr's raison d'etre" (raison d'être = French for
"reason for being"; the comment is English with one French phrase, not a French sentence).

What he changed vs my revid 192629 (`report_error(exception_ptr)` unified handler):
1. NOTES — added the raison d'être paragraph:
   "make_exception_ptr creates an exception_ptr without the program having to throw and catch the
   exception. It is intended for code that hands an error over to another part of the program,
   typically another thread, without raising it locally, for example
   promise.set_exception(std::make_exception_ptr(e)) (see std::promise::set_exception)."
2. EXAMPLE — replaced with a promise/future cross-thread example:
   worker `read_sensor(std::promise<double>, bool connected)` calls
   `result.set_exception(std::make_exception_ptr(std::runtime_error("sensor not connected")))`
   (or set_value(21.5)); main loops connected∈{true,false}, `f.get()` rethrows, catches
   const std::exception& → output: `reading: 21.5` / `error: sensor not connected`.
3. Page collapsed back to ONE example (192624 had two, my 192629 merged, his 192670 rewrote).

Verified his code compiles and prints the stated output on GCC 16.2 and g++-11.4
(-std=c++17 -O2 -Wall -Wextra -pedantic -pthread).

Lesson: the example must show the PRODUCER side (build exception_ptr without throw/catch, hand
across threads); my version used current_exception() and showed only the consumer side.
Page is now the maintainer's version; do not revert.
