
// Readability helper: reduce noise by using macros to help set up the member prototypes.

#define SOURCE_TYPE																                        \
		ParamSetBySourceType source_type = PARAM_VALUE_IS_SET_BY_APPLICATION

#define SOURCE_REF																                        \
		ParamSetBySourceType source_type = PARAM_VALUE_IS_SET_BY_APPLICATION,							\
		ParamPtr source = nullptr

#define THE_4_HANDLERS_PROTO(type)																		\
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
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO(XYZTypedParam)) :									\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam)) :										\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  {}																																								\
XYZTypedParam(value_arg_decl, const char *name, const char *comment, THE_4_HANDLERS_PROTO(XYZTypedParam)) :															\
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
XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam))

#define MK_EXPLICIT_CONSTRUCTORS(XYZTypedParam, value_arg_decl)																										\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, THE_4_HANDLERS_PROTO(XYZTypedParam)) :							\
	XYZTypedParam(value, name, comment, owner, ParamState(), userdef_handlers)																						\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam)) :								\
	XYZTypedParam(value, name, comment, GlobalParams(), state, userdef_handlers)																					\
  {}																																								\
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, THE_4_HANDLERS_PROTO(XYZTypedParam)) :                                                \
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
explicit XYZTypedParam(value_arg_decl, const char *name, const char *comment, ParamsVector &owner, ParamState state, THE_4_HANDLERS_PROTO(XYZTypedParam))

