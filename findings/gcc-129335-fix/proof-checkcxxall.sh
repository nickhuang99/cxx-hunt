#!/bin/bash
B=/mnt/sda1/gccdev/gccs-build/15.3.0-checkcxxall
S=/mnt/sda1/gccdev/gccs/gcc-15.3.0-clean
echo "=== GCC 15.3.0 clean tarball + PR129335 patch only : bootstrap + check-c++-all ==="
echo "--- source: pt.cc outer_args=$(grep -c outer_args $S/gcc/cp/pt.cc)  error.cc aggr_printing_guard=$(grep -c aggr_printing_guard $S/gcc/cp/error.cc)  newtest=$(stat -c %s $S/gcc/testsuite/g++.dg/cpp23/class-deduction-inherited11.C) bytes"
echo "--- run.sh:"; cat $B/run.sh | grep -E "make |DONE" 
echo "--- run timestamps (stat):"
stat -c "%y  %s  %n" $B/build.log $B/check-cxx-all.log $B/gcc/testsuite/g++/g++.sum
echo "--- build.log: bootstrap proof"; grep -n "Comparing stages 2 and 3\|Comparison successful" $B/build.log | head -2
echo "--- g++.sum md5: $(md5sum $B/gcc/testsuite/g++/g++.sum)"
echo "--- g++.sum tail:"; tail -8 $B/gcc/testsuite/g++/g++.sum
echo "--- grep counts:"; for x in PASS XFAIL UNSUPPORTED FAIL XPASS UNRESOLVED; do printf "%s=%s " $x $(grep -c "^$x:" $B/gcc/testsuite/g++/g++.sum); done; echo
echo "--- FAIL/UNRESOLVED lines:"; grep "^FAIL:\|^UNRESOLVED:" $B/gcc/testsuite/g++/g++.sum
echo "--- new test PASS lines:"; grep "^PASS: g++.dg/cpp23/class-deduction-inherited11" $B/gcc/testsuite/g++/g++.sum
echo "--- cpp23 subset: PASS=$(grep "^PASS: g++.dg/cpp23/" $B/gcc/testsuite/g++/g++.sum | wc -l) FAIL=$(grep "^FAIL: g++.dg/cpp23/" $B/gcc/testsuite/g++/g++.sum | wc -l)"
echo "--- DONE: $(cat $B/DONE)"
echo "--- xg++: $($B/gcc/xg++ --version | head -1)"
