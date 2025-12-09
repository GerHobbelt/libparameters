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

		IntParam* add(const int value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntParam));
		BoolParam* add(const bool value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolParam));
		DoubleParam* add(const double value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleParam));
		StringParam* add(const std::string &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam));
		StringParam* add(const char *value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam));

		IntSetParam* add(const std::vector<int> value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntSetParam));
		BoolSetParam* add(const std::vector<bool> value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolSetParam));
		DoubleSetParam* add(const std::vector<double> value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleSetParam));
		FloatSetParam* add(const std::vector<float> value, THE_4_HANDLERS_PROTO_4_SURPLUS(FloatSetParam));
		StringSetParam* add(const std::vector<std::string> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));
		StringSetParam* add(const std::vector<const char *> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));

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
