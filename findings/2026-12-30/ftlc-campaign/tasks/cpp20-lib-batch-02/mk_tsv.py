import sys, os, re, glob
D = os.path.dirname(os.path.abspath(__file__))

rows = [
 ("P0528R3","Atomic Compare-And-Exchange with padding bits","P0528R3","p0528r3-atomic-padding-cas"),
 ("P0019R8","std::atomic_ref","P0019R8","p0019r8-atomic_ref"),
 ("P0458R2","contains() member function of associative containers","P0458R2","p0458r2-contains"),
 ("P0475R1","DR11: Guaranteed copy elision for piecewise construction","P0475R1","p0475r1-piecewise-copy-elision"),
 ("P0476R2","std::bit_cast()","P0476R2","p0476r2-bit_cast"),
 ("P0556R3P1956R1","Integral power-of-2 operations (bit_ceil/bit_floor/bit_width/has_single_bit)","P0556R3P1956R1","p0556r3-bitops"),
 ("P0646R1","Improving the return value of erase-like algorithms","P0646R1","p0646r1-erase-return-iterator"),
 ("P0722R3","std::destroying_delete_t","P0722R3","p0722r3-destroying_delete"),
 ("P0758R1","std::is_convertible (destruction as part of the conversion)","P0758R1","p0758r1-is_convertible"),
 ("P0769R2","Add std::shift_left/right to <algorithm>","P0769R2","p0769r2-shift_left_right"),
 ("P0879R0","Constexpr for std::swap() and swap related functions","P0879R0","p0879r0-constexpr-swap"),
 ("P0887R1","std::type_identity","P0887R1","p0887r1-type_identity"),
 ("P0898R3","Concepts library","P0898R3","p0898r3-concepts-library"),
 ("P1023R0","constexpr comparison operators for std::array","P1023R0","p1023r0-array-constexpr-compare"),
 ("P0318R1","std::unwrap_ref_decay and std::unwrap_reference","P0318R1","p0318r1-unwrap_ref_decay"),
 ("P0356R5","std::bind_front()","P0356R5","p0356r5-bind_front"),
 ("P0357R3","std::reference_wrapper for incomplete types","P0357R3","p0357r3-reference_wrapper-incomplete"),
 ("P0487R1","Fixing operator>>(basic_istream&, CharT*)","P0487R1","p0487r1-istream-extract-charptr"),
 ("P0482R6","Library support for char8_t","P0482R6","p0482r6-char8_t"),
 ("P0591R4","Utility functions to implement uses-allocator construction","P0591R4","p0591r4-uses-allocator-construction"),
]

out = []
for fid, feat, paper, slug in rows:
    rp = os.path.join(D, slug, "result.txt")
    txt = open(rp).read()
    m = re.search(r"-- case : gcc_cc=(\d+) clang_cc=(\d+) ftlc_cc=(\d+) clang_c\+\+11hdr=(\d+)", txt)
    gcc_cc, clang_cc, ftlc_cc, c11 = m.groups()
    def run_md5(tool):
        mm = re.search(tool + r" run_rc=(\d+) md5=([0-9a-f]{32})", txt)
        return (mm.group(1), mm.group(2)) if mm else None
    g, c, f = run_md5("gcc"), run_md5("clang"), run_md5("ftlc")
    # verdict: this batch's 20 cases are all positive/valid cases -> three-way agree => 支持
    if gcc_cc == clang_cc == ftlc_cc == "0" and g and c and f:
        same = (g == c == f)
        verdict = "支持" if same else "DIFF"
        note = "case same out md5 %s; three-way identical" % f[1]
    else:
        same = False
        verdict = "DIFF"
        note = "compile/run rc differ"
    out.append("\t".join([fid, feat, paper, gcc_cc, clang_cc, ftlc_cc, str(same).lower(), verdict, note]))
open(os.path.join(D, "batch-result.tsv"), "w").write("\n".join(out) + "\n")
print(len(out), "rows")
