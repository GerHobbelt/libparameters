/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_SHORTHAND_H_
#define _LIB_PARAMS_CLASSES_SHORTHAND_H_

#include <parameters/dll_export_helper.h>
#include <parameters/impl/internal_dev_diagnostics.h>
#include <parameters/parameter_class_fundamentals.h>
#include <parameters/parameter_class_small_value_typed.h>
#include <parameters/parameter_class_value_typed.h>
#include <parameters/parameter_class_string.h>
#include <parameters/parameter_class_ref_typed.h>
#include <parameters/parameter_class_userdef.h>
#include <parameters/parameter_class_vector_value_typed.h>
#include <parameters/parameter_class_vector_ref_typed.h>
#include <parameters/parameter_class_assistant.h>
#include <parameters/parameter_sets.h>
#include <parameters/fmt-support.h>
#include <cstdint>
#include <string>
#include <vector>
#include <type_traits>


namespace parameters {

	// see note above: these must be using statements, not derived classes, or otherwise the constructor/operator delete instructions in that base template won't deliver as expected!

	using Int32Param = ValueTypedParam<int32_t, BasicValueParamParseAssistant, INT32_PARAM>;
	using UInt32Param = ValueTypedParam<uint32_t, BasicValueParamParseAssistant, UINT32_PARAM>;
	using Int64Param = ValueTypedParam<int64_t, BasicValueParamParseAssistant, INT64_PARAM>;
	using UInt64Param = ValueTypedParam<uint64_t, BasicValueParamParseAssistant, UINT64_PARAM>;

	using IntParam = ValueTypedParam<int, BasicValueParamParseAssistant, INT_PARAM>;

	using BoolParam = SmallValueTypedParam<bool, BasicValueParamParseAssistant, BOOL_PARAM>;

	using Int8Param = SmallValueTypedParam<int8_t, BasicValueParamParseAssistant, INT8_PARAM>;
	using UInt8Param = SmallValueTypedParam<uint8_t, BasicValueParamParseAssistant, UINT8_PARAM>;
	using Int16Param = SmallValueTypedParam<int16_t, BasicValueParamParseAssistant, INT16_PARAM>;
	using UInt16Param = SmallValueTypedParam<uint16_t, BasicValueParamParseAssistant, UINT16_PARAM>;

	using Double80Param = ValueTypedParam<long double, BasicValueParamParseAssistant, DOUBLE_80_PARAM>;
	using DoubleParam = ValueTypedParam<double, BasicValueParamParseAssistant, DOUBLE_PARAM>;
	using FloatParam = ValueTypedParam<float, BasicValueParamParseAssistant, FLOAT_PARAM>;

	using StringParam = StringTypedParam<std::string, BasicStringParamParseAssistant, STRING_PARAM>;
	using WStringParam = StringTypedParam<std::wstring, BasicStringParamParseAssistant, WSTRING_PARAM>;

	// --------------------------------------------------------------------------------------------------

	using StringSetParam = VectorTypedParam<std::string, BasicVectorParamParseAssistant, STRING_SET_PARAM>;
	using IntSetParam = VectorTypedParam<int, BasicVectorParamParseAssistant, INT_SET_PARAM>;
	using BoolSetParam = VectorTypedParam<bool, BasicVectorParamParseAssistant, BOOL_SET_PARAM>;
	using DoubleSetParam = VectorTypedParam<double, BasicVectorParamParseAssistant, DOUBLE_SET_PARAM>;
	using FloatSetParam = VectorTypedParam<float, BasicVectorParamParseAssistant, FLOAT_SET_PARAM>;

	// ==================================================================================================

	//DECL_FMT_FORMAT_PARAMOBJTYPE(Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Param);

	DECL_FMT_FORMAT_PARAMOBJTYPE(IntParam);

	DECL_FMT_FORMAT_PARAMOBJTYPE(Int8Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Int16Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Int32Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Int64Param);

	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt8Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt16Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt32Param);
	DECL_FMT_FORMAT_PARAMOBJTYPE(UInt64Param);

	DECL_FMT_FORMAT_PARAMOBJTYPE(FloatParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(DoubleParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(Double80Param);

	DECL_FMT_FORMAT_PARAMOBJTYPE(BoolParam);

	DECL_FMT_FORMAT_PARAMOBJTYPE(StringParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(WStringParam);

	DECL_FMT_FORMAT_PARAMOBJTYPE(StringSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(BoolSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(IntSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(FloatSetParam);
	DECL_FMT_FORMAT_PARAMOBJTYPE(DoubleSetParam);

}

#endif
