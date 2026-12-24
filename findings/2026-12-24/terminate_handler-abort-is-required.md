# Is std::abort() inside a user terminate_handler redundant? NO — standard requires it.

Operator question: "Set terminate 自己就已经会调用 abort 了吧？你的例子里面多此一举……把 abort 去掉看它会不会退出"

Findings:
1. The cppreference sentence the operator quoted describes the DEFAULT handler
   ("The C++ implementation provides a default std::terminate_handler function, which calls
   std::abort(). If the null pointer value is installed ... may restore the default handler").
   After std::set_terminate(h), std::terminate() calls h — not the default handler.
2. Standard 17.9.5.1 [terminate.handler] (local full text cxx-2026-12-02/support.html):
   /2 Required behavior: "A terminate_handler shall terminate execution of the program without
   returning to the caller." /3 Default behavior: "The implementation's default terminate_handler
   calls abort()."
   So a user handler that returns normally violates Required behavior → UB.
3. libstdc++ 15.3.0 source libstdc++-v3/libsupc++/eh_terminate.cc:
   __cxxabiv1::__terminate(handler){ try { handler(); std::abort(); } catch(...) { std::abort(); } }
   — GCC backs up the requirement with its own abort() after the handler returns. That is
   implementation insurance, NOT a standard guarantee.
4. Measured with abort() removed from the handler on GCC 11.4.0 / 14.4.0 / 15.3.0 / 16.2.0:
   all four exit rc=134 (SIGABRT), via that libstdc++ fallback abort, both for uncaught throw
   and for a direct std::terminate() call.
5. LWG issue 2088 "[std::terminate problem]" discussion quotes [terminate.handler]/2;
   cppreference's own cpp/error/set_terminate example also calls std::abort() inside the handler.

Reply sent: msgid <gopi-163-hp-af62593803fa@163.com>.
