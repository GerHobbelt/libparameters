
// Readability helper: reduce noise by using macros to help set up the member prototypes.



// --------------------------------------------------------------------------------------------------




#define THE_4_HANDLERS_PROTO(type)																		\
      const type::TheEventHandlers& userdef_handlers

#define THE_4_HANDLERS_PROTO_4_SURPLUS(type)															\
      const char *name, const char *comment, ParamState state = {},	                      				\
	  const type::TheEventHandlers& userdef_handlers = type::TheEventHandlers()



// --------------------------------------------------------------------------------------------------



#define THE_4_HANDLERS_PROTO_4_IMPL(type)																\
      const type::TheEventHandlers& userdef_handlers

#define THE_4_HANDLERS_PROTO_4_SURPLUS_IMPL(type)														\
      const char *name, const char *comment, ParamState state,	                   						\
	  const type::TheEventHandlers& userdef_handlers



// --------------------------------------------------------------------------------------------------


#define MK_VALUE_CONSTRUCTOR_HEAD(pointer_type)								\
		template <typename V>												\
		requires(															\
			std::enable_if_t<												\
				std::conjunction<											\
					std::is_convertible<V, pointer_type> ,					\
					std::negation< std::is_null_pointer<V> >				\
				>::type														\
				, bool>::value												\
		)

#define MK_VALUE_CONSTRUCTOR_HEAD2()    									\
		template 															\
		requires(															\
			std::enable_if_t<												\
				std::conjunction<											\
					std::is_convertible<T, pointer_type> ,					\
					std::negation< std::is_null_pointer<V> >				\
				>::type														\
				, bool>::value												\
		)


#define MK_CONSTRUCTORS(XYZTypedParam, hot_mess, V)																																\
hot_mess																																				\
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO(XYZTypedParam)) :											\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  {}																																								\
hot_mess																																				\
XYZTypedParam(V value, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam)) :												\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  {}																																								\
hot_mess																																				\
XYZTypedParam(V value, const char *name, const char *comment, THE_4_HANDLERS_PROTO(XYZTypedParam)) :													\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), userdef_handlers)																				\
  {}																																								\
hot_mess																																				\
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, ParamState state) :													\
	XYZTypedParam(value, name, comment, owner, state, XYZTypedParam::TheEventHandlers())																			\
  {}																																								\
hot_mess																																				\
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner) :																	\
	XYZTypedParam(value, name, comment, owner, ParamState(), XYZTypedParam::TheEventHandlers())																		\
  {}																																								\
hot_mess																																				\
XYZTypedParam(V value, const char *name, const char *comment, ParamState state) :																		\
	XYZTypedParam(value, name, comment, GlobalParams(), state, XYZTypedParam::TheEventHandlers())																	\
  {}																																								\
hot_mess																																				\
XYZTypedParam(V value, const char *name, const char *comment) :																						\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), XYZTypedParam::TheEventHandlers())															\
  {}																																								\



#define MK_EXPLICIT_CONSTRUCTORS(XYZTypedParam, value_arg_decl)																										\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO(XYZTypedParam)) :									\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  {}																																								\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam)) :										\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  {}																																								\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment, THE_4_HANDLERS_PROTO(XYZTypedParam)) :												            \
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), userdef_handlers)																				\
  {}																																								\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment, ParamsVector &owner, ParamState state) :										\
	XYZTypedParam(value, name, comment, owner, state, XYZTypedParam::TheEventHandlers())																			\
  {}																																								\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment, ParamsVector &owner) :															\
	XYZTypedParam(value, name, comment, owner, ParamState(), XYZTypedParam::TheEventHandlers())																		\
  {}																																								\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment, ParamState state) :																\
	XYZTypedParam(value, name, comment, GlobalParams(), state, XYZTypedParam::TheEventHandlers())																	\
  {}																																								\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment) :																				\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), XYZTypedParam::TheEventHandlers())															\
  {}																																								\
explicit XYZTypedParam(value_arg_decl value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam))

// resolve value '0' as of type T instead of as a `const char *` nullptr: '0' causes umbiguity compiler errors
// if we don't deal with this value specially in our constructors:
// https://stackoverflow.com/questions/57101872/literal-0-being-a-valid-candidate-for-int-and-const-string-overloads-causes-a
// Hence we use some type_traits-based templated constructor generation in the macro below, as per:
// https://stackoverflow.com/questions/40250368/using-stdenable-if-with-anonymous-type-parameters
//
// Now here's how the experiemental constructor looked like when we finally got it working in commit SHA-1: 7879021cea5a40adc03bab6ae2bb57a142b58ada:
//
//		template <typename V>
//		requires(
//			std::enable_if_t<
//				std::conjunction<
//					std::is_convertible<V, const char *> ,
//					std::negation< std::is_null_pointer<V> >
//				>::type
//				, bool>::value
//		)
//		SmallValueTypedParam(V value, const char *name, const char *comment, ParamsVector &owner):
//			SmallValueTypedParam(T(!value), name, comment, owner, ParamState(), SmallValueTypedParam::TheEventHandlers())
//		{ /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }
//
// while the other `T *` pointer-to-T-typed-value constructor reads as:
//
//		template <typename V>
//		requires(
//			std::enable_if_t<
//				std::conjunction<
//					std::is_convertible<V, T *> ,
//					std::negation< std::is_null_pointer<V> >
//				>::type
//				, bool>::value
//		)
//		SmallValueTypedParam(V value, const char *name, const char *comment, ParamsVector &owner):
//			SmallValueTypedParam(!!value, name, comment, owner, ParamState(), SmallValueTypedParam::TheEventHandlers())
//		{ /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }
//
// which means that, YES, we need separate macros for the `const char *` constructor set and the `T *` constructor set:
// I have not tackled the scenario yet where `T *` is convertible to `const char *` and consequently we expect to need more requirement checks then.
//
// That's why I'd rather do this as a double set of macros, rather than doing it in one-for-both. EFF the code duplication...
//

#define MK_NON_NULLPTR_STRING_PTR_CONSTRUCTORS(XYZTypedParam, value_arg_decl)																						\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO(XYZTypedParam)) :															\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam)) :																\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, THE_4_HANDLERS_PROTO(XYZTypedParam)) :																				\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), userdef_handlers)																				\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, ParamState state) :																\
	XYZTypedParam(value, name, comment, owner, state, XYZTypedParam::TheEventHandlers())																			\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner) :																				\
	XYZTypedParam(value, name, comment, owner, ParamState(), XYZTypedParam::TheEventHandlers())																		\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamState state) :																					\
	XYZTypedParam(value, name, comment, GlobalParams(), state, XYZTypedParam::TheEventHandlers())																	\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment) :																										\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), XYZTypedParam::TheEventHandlers())															\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam))


#define MK_VALUE_CONSTRUCTOR_HEAD2(pointer_type)							\
		template <typename V>												\
		requires(															\
			std::enable_if_t<												\
				std::conjunction<											\
					std::is_convertible<V, pointer_type> ,					\
					std::negation< std::is_convertible<V, const char *> > ,	\
					std::negation< std::is_null_pointer<V> >				\
				>::type														\
				, bool>::value												\
		)


#define MK_NON_NULLPTR_VALUE_PTR_CONSTRUCTORS(XYZTypedParam, value_arg_decl)																						\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO(XYZTypedParam)) :															\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam)) :																\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, THE_4_HANDLERS_PROTO(XYZTypedParam)) :																				\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), userdef_handlers)																				\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, ParamState state) :																\
	XYZTypedParam(value, name, comment, owner, state, XYZTypedParam::TheEventHandlers())																			\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner) :																				\
	XYZTypedParam(value, name, comment, owner, ParamState(), XYZTypedParam::TheEventHandlers())																		\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamState state) :																					\
	XYZTypedParam(value, name, comment, GlobalParams(), state, XYZTypedParam::TheEventHandlers())																	\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment) :																										\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), XYZTypedParam::TheEventHandlers())															\
  { }																																								\
MK_VALUE_CONSTRUCTOR_HEAD2(value_arg_decl)																														    \
XYZTypedParam(V value, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam))

