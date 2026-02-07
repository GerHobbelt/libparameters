/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_VECTOR_SURPLUS_SETS_H_
#define _LIB_PARAMS_VECTOR_SURPLUS_SETS_H_

#include <parameters/parameter_classes.h>
#include <parameters/parameter_sets.h>
#include <parameters/parameter_class_shorthand.h>

#include <cstdint>
#include <string>
#include <vector>
#include <unordered_map>
//#if defined(__cpp_lib_expected)
//#include <expected>
//#endif

#include <parameters/sourceref_defstart.h>


namespace parameters {

	// A set (vector) of surplus parameters, i.e. parameters which are defined at run-time, rather than at compile-time.
	// This SurplusParamsVector class is the owner of each of these (heap allocated) parameters, which are created on demand
	// when calling the add() method.
	class SurplusParamsVector: public ParamsVector {
	public:
		SurplusParamsVector() = delete;
		SurplusParamsVector(const char* title);
		//SurplusParamsVector(const char *title, std::initializer_list<ParamPtr> vecs);

		~SurplusParamsVector();

		Result<IntParam> add(const int value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntParam));
		Result<BoolParam> add(const bool value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolParam));
		Result<DoubleParam> add(const double value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleParam));
		Result<FloatParam> add(const float value, THE_4_HANDLERS_PROTO_4_SURPLUS(FloatParam));
		Result<StringParam> add(const std::string &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam));
		Result<StringParam> add(const char *value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam));

#if 01
		// if we give these the same add() interface, we'll get a confused compiler:
		//     error C2668: 'parameters::SurplusParamsVector::add': ambiguous call to overloaded function
		// hence we provide *specific* add_{ui}() methods instead:
		Result<Int8Param> add_i(const int8_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int8Param));
		Result<Int16Param> add_i(const int16_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int16Param));
		Result<Int32Param> add_i(const int32_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int32Param));
		Result<Int64Param> add_i(const int64_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int64Param));

		Result<UInt8Param> add_ui(const uint8_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt8Param));
		Result<UInt16Param> add_ui(const uint16_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt16Param));
		Result<UInt32Param> add_ui(const uint32_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt32Param));
		Result<UInt64Param> add_ui(const uint64_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt64Param));
#endif

		Result<IntSetParam> add(const std::vector<int> value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntSetParam));
		Result<BoolSetParam> add(const std::vector<bool> value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolSetParam));
		Result<DoubleSetParam> add(const std::vector<double> value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleSetParam));
		Result<FloatSetParam> add(const std::vector<float> value, THE_4_HANDLERS_PROTO_4_SURPLUS(FloatSetParam));
		Result<StringSetParam> add(const std::vector<std::string> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));
		Result<StringSetParam> add(const std::vector<const char *> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));

#if 01
		Result<IntSetParam> add_vs(const std::initializer_list<int> value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntSetParam));
		Result<BoolSetParam> add_vs(const std::initializer_list<bool> value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolSetParam));
		Result<DoubleSetParam> add_vs(const std::initializer_list<double> value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleSetParam));
		Result<FloatSetParam> add_vs(const std::initializer_list<float> value, THE_4_HANDLERS_PROTO_4_SURPLUS(FloatSetParam));

		Result<StringSetParam> add_ss(const std::initializer_list<std::string> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));
		Result<StringSetParam> add_ss(const std::initializer_list<const char *> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));
#endif

		// These methods create dynamic parameters, but due to their interface/nature, these DO NOT
		// support setting up a bunch of callback methods as well.
		Result<Param> add(ParamType type, const std::string &value, const char *name, const char *comment, ParamState state = {});
		Result<Param> add(ParamType type, const char *value, const char *name, const char *comment, ParamState state = {});

	protected:
		void add(ParamPtr param_ref);
		void add(std::initializer_list<ParamPtr> vecs);

	public:
		friend class ParamsVectorSet;
		friend class Snapshot;
	};

} // namespace 

// --------------------------------------------------------------------------------------------------

// remove the macros to help set up the member prototypes

#include <parameters/sourceref_defend.h>

#endif
