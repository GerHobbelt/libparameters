/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_CLASSES_SHORTHAND_H_
#define _LIB_PARAMS_CLASSES_SHORTHAND_H_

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

	using DoubleParam = ValueTypedParam<double, BasicValueParamParseAssistant, DOUBLE_PARAM>;
	using FloatParam = ValueTypedParam<float, BasicValueParamParseAssistant, FLOAT_PARAM>;

	using StringParam = StringTypedParam<std::string, BasicStringParamParseAssistant, STRING_PARAM>;

	// --------------------------------------------------------------------------------------------------

	using StringSetParam = VectorTypedParam<std::string, BasicVectorParamParseAssistant, STRING_SET_PARAM>;
	using IntSetParam = VectorTypedParam<int, BasicVectorParamParseAssistant, INT_SET_PARAM>;
	using BoolSetParam = VectorTypedParam<bool, BasicVectorParamParseAssistant, BOOL_SET_PARAM>;
	using DoubleSetParam = VectorTypedParam<double, BasicVectorParamParseAssistant, DOUBLE_SET_PARAM>;
	using FloatSetParam = VectorTypedParam<float, BasicVectorParamParseAssistant, FLOAT_SET_PARAM>;

	// --------------------------------------------------------------------------------------------------

	template<class T>
	struct std_hash {
		static_assert(std::is_base_of<Param, T>::value, "T must inherit from parameters::Param");

		std::size_t operator()(const T& param) const noexcept {
			std::size_t h = std::hash<std::string>{}(param.name_str());
			return h;
		}
	};

	// --------------------------------------------------------------------------------------------------

	// https://quuxplusone.github.io/blog/2023/04/21/format-part-1/

	template <class T>
	struct std_formatter {
		static_assert(std::is_base_of<Param, T>::value, "T must inherit from parameters::Param");

		constexpr auto parse(std::format_parse_context& ctx) {
			auto pos = ctx.begin();
			return pos;
		}

		template<typename FormatContext>
		auto format(const T& param, FormatContext& ctx) const {
			return std::format_to(ctx.out(), "{}: {}", param.name_str(), param.value());
		}
	};

}

// --------------------------------------------------------------------------------------------------

namespace std {

#define MK_STD_HELPERS(Int32Param)																					\
																													\
	template<>																										\
	struct hash<parameters::Int32Param> : public ::parameters::std_hash<parameters::Int32Param> {					\
		using ::parameters::std_hash<parameters::Int32Param>::operator ();											\
	};																												\
																													\
	/* -------------------------------------------------------------------------------------------------- */		\
																													\
	/* https://quuxplusone.github.io/blog/2023/04/21/format-part-1/ */												\
																													\
	template <>																										\
	struct std::formatter<parameters::Int32Param> : public parameters::std_formatter<parameters::Int32Param> {		\
		using parameters::std_formatter<parameters::Int32Param>::parse;												\
																													\
		template<typename FormatContext>																			\
		auto format(const parameters::Int32Param& param, FormatContext& ctx) const {								\
			return std::format_to(ctx.out(), "{}: {}", param.name_str(), param.value());							\
		}																											\
	}


	MK_STD_HELPERS(Int32Param);
	MK_STD_HELPERS(UInt32Param);
	MK_STD_HELPERS(Int64Param);
	MK_STD_HELPERS(UInt64Param);

	// fix error C2766: explicit specialization; 'std::hash<parameters::Int32Param>' has already been defined
	//                  see previous definition of 'std::hash<parameters::Int32Param>'
	// This happens because in MSVC int32_t is typedef/equivalent to int.
#if !defined(_MSC_VER) && !defined(_WIN32)
	MK_STD_HELPERS(IntParam);
#endif

	MK_STD_HELPERS(BoolParam);
	MK_STD_HELPERS(Int8Param);
	MK_STD_HELPERS(UInt8Param);
	MK_STD_HELPERS(Int16Param);
	MK_STD_HELPERS(UInt16Param);

	MK_STD_HELPERS(DoubleParam);
	MK_STD_HELPERS(FloatParam);

	MK_STD_HELPERS(StringParam);

	// --------------------------------------------------------------------------------------------------

	MK_STD_HELPERS(StringSetParam);
	MK_STD_HELPERS(IntSetParam);
	MK_STD_HELPERS(BoolSetParam);
	MK_STD_HELPERS(DoubleSetParam);

	// --------------------------------------------------------------------------------------------------

	// template instances:

	// ready-made template instances:
	template <>
	IntParam *ParamsVectorSet::find<IntParam>(
			const char *name) const;
	template <>
	BoolParam *ParamsVectorSet::find<BoolParam>(
			const char *name) const;
	template <>
	DoubleParam *ParamsVectorSet::find<DoubleParam>(
			const char *name) const;
	template <>
	StringParam *ParamsVectorSet::find<StringParam>(
			const char *name) const;
	template <>
	Param *ParamsVectorSet::find<Param>(
			const char *name) const;

} // namespace 

#endif
