namespace llvm { namespace orc {
struct GNT {}; struct Buf {};
template <class T> struct Impl2 { Impl2(T) {} };
struct EPC { struct H {}; };
}}
namespace std {
template <class T> struct del {};
template <class T, class D> struct impl {
  template <class Del> impl(T *, Del &&, llvm::orc::EPC::H *) {}
};
template <class T, class D, bool B> struct data : impl<T, D> { using impl<T, D>::impl; };
}
void g() {
  llvm::orc::GNT *p = nullptr;
  std::data<llvm::orc::GNT, std::del<llvm::orc::GNT>, true>
      d(p, std::del<llvm::orc::Impl2<llvm::orc::EPC::H>>(), nullptr);
}
