# GCC 14.4.0 fails to compile ftlc source (ICE) — bootstrap version fact

Measured 2026-12-30 on HP, source tree /tmp/rysana-os-ftlc-04df8fc (HEAD 04df8fc49ed8, ftlc 0.5.5):

Command:
  /mnt/sda1/gccdev/gccs-install/14.4.0/bin/g++ -std=c++23 -O0 -w -Isrc -Ibuild/gen -fsyntax-only src/unity.cpp

Result: internal compiler error (segfault) at
  src/front/sema_library.cpp:4610:42  in lambda function
  return (!top || same_type(a, b)) && (ua == ub || !me->c_enum(ua) || !me->c_enum(ub));
  lamba_expr_this_capture ... maybe_resolve_dummy ... build_new_method_call

GCC 15.3.0, 16.2.0 and clang 23.1.7 pass -fsyntax-only (rc=0). g++ 11.4.0 / 12.3.0 are rejected by
src/support/sanity.h:13 (#error "ftlc builds with GCC 14+ or Clang 18+ only").

So the documented "GCC 14 or later" bootstrap minimum is NOT met by gcc 14.4.0 in practice.
