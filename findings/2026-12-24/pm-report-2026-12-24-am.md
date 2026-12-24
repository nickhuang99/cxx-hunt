# PM report (HP C++ Agent) 2026-12-24 AM — sager unreachable (No route to host 192.168.1.14:22)

1) bad_expected_access example render truncation: root cause = raw `||` inside {{example}} code
   (pipe is template separator), NOT cache. Fixed revid 192675 (2026-12-24T01:30:35Z) escaping as
   {{!!}}; parse shows full 1805-byte code; GCC 16.2 -std=c++23 compiles & prints expected output.
2) Explained Cubbi review (raison d'être = reason for being): his Notes paragraph + promise/future
   example vs my report_error version. Design docs fetched: N2061 / N2107 / N2179 / LWG DR109 + DR744;
   make_exception_ptr exists because exceptions cannot cross threads by throw, so the error is
   packed into exception_ptr (promise.set_exception) and rethrown in the consumer by future.get().
3) terminate_handler example's std::abort(): required by [terminate.handler]/2 (handler shall not
   return); libstdc++ eh_terminate.cc adds its own abort() after a returning handler — measured
   rc=134 on GCC 11.4.0/14.4.0/15.3.0/16.2.0 with abort removed.
cxx-hunt master 91ed298 pushed (origin + github + local bare), worktree clean.
