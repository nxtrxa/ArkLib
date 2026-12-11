#ifndef ARKLIB_INTERFACES_DYNAMIC_BUFFER
#define ARKLIB_INTERFACES_DYNAMIC_BUFFER


#define ark_impl_dynamic_buffer(Typename)                                                                              \
	ark_struct_interface (                                                                                             \
		ark_dynamic_buffer, ark_dynamic_buffer, , sz _size; sz _capacity;                                              \
		Typename _data[] __attr_counted_by__ (_size);                                                                  \
	)

#endif /* ARKLIB_INTERFACES_DYNAMIC_BUFFER */
