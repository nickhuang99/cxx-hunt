# make_exception_ptr — committee design history (from open-std.org originals)

- N2061 (Beman Dawes, 2006-09-08) "Library Exception Propagation Support":
  motivation — an exception escaping a thread calls std::terminate(); users want it propagated to the
  joiner instead of being turned into error codes; requires exact type propagation without slicing.
  https://open-std.org/jtc1/sc22/wg21/docs/papers/2006/n2061.html
- N2107 (Maurer & Meredith, 2006-10-13) "Exception Propagation across Threads":
  "jointly agreed: exceptions be rethrown when joining a thread that terminated with an uncaught
  exception".  https://open-std.org/jtc1/sc22/wg21/docs/papers/2006/n2107.html
- N2179 (Peter Dimov, 2007-03-03) "Language Support for Transporting Exceptions between Threads":
  the exception_ptr / current_exception / rethrow_exception / copy_exception proposal.
  "move an exception from one thread to another";
  `copy_exception(E e)` Effects: as if try{throw e;}catch(...){return current_exception();}
  [Note: provided for convenience and efficiency reasons.]
  https://open-std.org/jtc1/sc22/wg21/docs/papers/2007/n2179.html
- LWG DR 109 (Dimov, 2009-05-13) "copy_exception name misleading" → renamed to make_exception_ptr.
- DR 744 (Alisdair Meredith, 2007-10-10): "the original motivation for this API" is storing a
  caught exception_ptr in one thread and rethrowing in another.
- Standard 17.9.7 [propagation]: make_exception_ptr(E e) Effects "as if try{throw e;}catch(...){return current_exception();}".

Plain-language summary sent to operator (msgid gopi-163-hp-9f1e23dca8c8@163.com):
an error has already occurred in the producer (e.g. sensor not connected); C++ exceptions cannot cross
threads by throw, so the error object is packed into an exception_ptr (make_exception_ptr = the
"pack" helper when you are not inside a catch) and handed over via promise::set_exception; the
consumer's future.get() rethrows it in the consumer's thread, where an ordinary try/catch handles it.
