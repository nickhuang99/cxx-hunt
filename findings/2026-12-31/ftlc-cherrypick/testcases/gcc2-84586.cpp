#ifdef USING_DIFFERENT_NAME
	#define NAME type_
#else
	#define NAME type
#endif
#define BASE tuple_element_t<0,std::tuple<base<T>>>