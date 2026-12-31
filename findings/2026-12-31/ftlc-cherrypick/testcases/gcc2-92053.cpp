template<typename _Tp, typename... _Args>
unique_ptr<_Tp> make_unique(_Args&&... __args)
{ return unique_ptr<_Tp>(new _Tp(static_cast<_Args&&>(__args)...)); }