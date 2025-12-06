
// Readability helper: reduce noise by using macros to help set up the member prototypes.

#define THE_4_HANDLERS_PROTO																			\
      const TheEventHandlers& userdef_handlers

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


#define MK_CONSTRUCTORS(XYZTypedParam, value_arg_decl)																												\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO) :													\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO) :														\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, THE_4_HANDLERS_PROTO) :																		\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), userdef_handlers)																				\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state) :														\
	XYZTypedParam(value, name, comment, owner, state, XYZTypedParam::TheEventHandlers())																			\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner) :																			\
	XYZTypedParam(value, name, comment, owner, ParamState(), XYZTypedParam::TheEventHandlers())																		\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state) :																			\
	XYZTypedParam(value, name, comment, GlobalParams(), state, XYZTypedParam::TheEventHandlers())																	\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment) :																								\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), XYZTypedParam::TheEventHandlers())															\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO)

#define MK_EXPLICIT_CONSTRUCTORS(XYZTypedParam, value_arg_decl)																										\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO) :											\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO) :												\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, THE_4_HANDLERS_PROTO) :												                \
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), userdef_handlers)																				\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state) :												\
	XYZTypedParam(value, name, comment, owner, state, XYZTypedParam::TheEventHandlers())																			\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner) :																\
	XYZTypedParam(value, name, comment, owner, ParamState(), XYZTypedParam::TheEventHandlers())																		\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state) :																	\
	XYZTypedParam(value, name, comment, GlobalParams(), state, XYZTypedParam::TheEventHandlers())																	\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment) :																						\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), XYZTypedParam::TheEventHandlers())															\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO)

// resolve value '0' as of type T instead of as a `const char *` nullptr: '0' causes umbiguity compiler errors
// if we don't deal with this value specially in our constructors:
// https://stackoverflow.com/questions/57101872/literal-0-being-a-valid-candidate-for-int-and-const-string-overloads-causes-a
// Hence we use some type_traits-based templated constructor generation in the macro below, as per:
// https://stackoverflow.com/questions/40250368/using-stdenable-if-with-anonymous-type-parameters
#define MK_NON_NULL_VALUE_CONSTRUCTORS(XYZTypedParam, value_arg_decl)																								\
template <typename T>                                                                                \
	requires std::enable_if_t<!std::is_integral<T>::value>* = nullptr          \
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO) :													\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  { /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }																						\
template <typename T, std::enable_if_t<!std::is_integral<T>::value>* = nullptr>                                                                                \
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO) :														\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  { /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }																						\
template <typename T, std::enable_if_t<!std::is_integral<T>::value>* = nullptr>                                                                                \
XYZTypedParam(value_arg_decl, const char *name, const char *comment, THE_4_HANDLERS_PROTO) :																		\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), userdef_handlers)																				\
  { /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }																						\
template <typename T, std::enable_if_t<!std::is_integral<T>::value>* = nullptr>                                                                                \
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state) :														\
	XYZTypedParam(value, name, comment, owner, state, XYZTypedParam::TheEventHandlers())																			\
  { /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }																						\
template <typename T, std::enable_if_t<!std::is_integral<T>::value>* = nullptr>                                                                                \
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner) :																			\
	XYZTypedParam(value, name, comment, owner, ParamState(), XYZTypedParam::TheEventHandlers())																		\
  { /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }																						\
template <typename T, std::enable_if_t<!std::is_integral<T>::value>* = nullptr>                                                                                \
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state) :																			\
	XYZTypedParam(value, name, comment, GlobalParams(), state, XYZTypedParam::TheEventHandlers())																	\
  { /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }																						\
template <typename T, std::enable_if_t<!std::is_integral<T>::value>* = nullptr>                                                                                \
XYZTypedParam(value_arg_decl, const char *name, const char *comment) :																								\
	XYZTypedParam(value, name, comment, GlobalParams(), ParamState(), XYZTypedParam::TheEventHandlers())															\
  { /* static_assert(value != nullptr, "value argument cannot be nullptr or 0"); */ }																						\
template <typename T, std::enable_if_t<!std::is_integral<T>::value>* = nullptr>                                                                                \
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO)


