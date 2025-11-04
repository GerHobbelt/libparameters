
#include <parameters/parameters.h>

#include "internal_helpers.hpp"


namespace parameters {

#ifndef NDEBUG
	static inline void check_and_report_name_collisions(const char *name, const ParamsHashTableType &table) {
		if (table.contains(name)) {
			std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'", Utilities::GetApplicationName(), name, name);
			throw new std::logic_error(s);
		}
	}
	static inline void check_and_report_name_collisions(const char *name, std::vector<ParamPtr> &table) {
		for (Param *p : table) {
			if (ParamHash()(p->name_str(), name)) {
				std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'", Utilities::GetApplicationName(), name, name);
				throw new std::logic_error(s);
			}
		}
	}
#else
#define check_and_report_name_collisions(name, table)     ((void)0)
#endif




	//////////////////////////////////////////////////////////////////////////////////////////////
	//
	// SurplusParamVector
	//
	//////////////////////////////////////////////////////////////////////////////////////////////


// A set (vector) of surplus parameters, i.e. parameters which are defined at run-time, rather than at compile-time.
// This SurplusParamsVector class is the owner of each of these (heap allocated) parameters, which are created on demand
// when calling the add() method.

	SurplusParamsVector::SurplusParamsVector(const char* title)
		: ParamsVector(title)
	{}

#define THE_4_HANDLERS_PROTO_4_SURPLUS(type)																\
  const char *name, const char *comment, ParamState state, const type::TheEventHandlers& userdef_handlers


	SurplusParamsVector::~SurplusParamsVector() {}

	Result<IntParam> SurplusParamsVector::add(const int value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntParam)) {
		IntParam *param = new IntParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<BoolParam> SurplusParamsVector::add(const bool value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolParam)) {
		BoolParam *param = new BoolParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<DoubleParam> SurplusParamsVector::add(const double value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleParam)) {
		DoubleParam *param = new DoubleParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<StringParam> SurplusParamsVector::add(const std::string &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam)) {
		StringParam *param = new StringParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<IntSetParam> SurplusParamsVector::add(const std::vector<int> value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(IntSetParam)) {
		IntSetParam *param = new IntSetParam(value, assistant, name, comment, *this, state, assistant, userdef_handlers);
		add(param);
		return param;
	}
	Result<BoolSetParam> SurplusParamsVector::add(const std::vector<bool> value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolSetParam)) {
		BoolSetParam *param = new BoolSetParam(value, assistant, name, comment, *this, state, assistant, userdef_handlers);
		add(param);
		return param;
	}
	Result<DoubleSetParam> SurplusParamsVector::add(const std::vector<double> value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleSetParam)) {
		DoubleSetParam *param = new DoubleSetParam(value, assistant, name, comment, *this, state, assistant, userdef_handlers);
		add(param);
		return param;
	}
	Result<StringSetParam> SurplusParamsVector::add(const std::vector<std::string> &value, const BasicVectorParamParseAssistant &assistant, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam)) {
		StringSetParam *param = new StringSetParam(value, assistant, name, comment, *this, state, assistant, userdef_handlers);
		add(param);
		return param;
	}

	Result<StringParam> SurplusParamsVector::add(const char *value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam)) {
		StringParam *param = new StringParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}

	void SurplusParamsVector::add(ParamPtr param_ref) {
		ParamsVector::add(param_ref);
	}
	void SurplusParamsVector::add(std::initializer_list<ParamPtr> vecs) {
		ParamsVector::add(vecs);
	}

} // namespace tesseract
