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


namespace parameters {

#include <parameters/sourceref_defstart.h>

	// A set (vector) of surplus parameters, i.e. parameters which are defined at run-time, rather than at compile-time.
	// This SurplusParamsVector class is the owner of each of these (heap allocated) parameters, which are created on demand
	// when calling the add() method.
	class SurplusParamsVector: public ParamsVector {
	public:
		SurplusParamsVector() = delete;
		SurplusParamsVector(const char* title);
		//SurplusParamsVector(const char *title, std::initializer_list<ParamPtr> vecs);

		~SurplusParamsVector();

		void add(const int32_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntParam));
		void add(const bool value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolParam));
		void add(const double value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleParam));
		void add(const std::string &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam));
		void add(const char *value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam));

		void add(const std::vector<int32_t> value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(IntSetParam));
		void add(const std::vector<bool> value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolSetParam));
		void add(const std::vector<double> value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleSetParam));
		void add(const std::vector<std::string> &value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));
		void add(const std::vector<const char *> &value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam));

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
