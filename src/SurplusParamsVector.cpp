
#include <parameters/parameters.h>

#include "internal_helpers.hpp"


namespace parameters {

#ifndef NDEBUG
	static inline void check_and_report_name_collisions(const char *name, const ParamsHashTableType &table) {
		if (table.contains(name)) {
			std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'", AppUtilities::GetApplicationName(), name, name);
			throw std::logic_error(s);
		}
	}
	static inline void check_and_report_name_collisions(const char *name, std::vector<ParamPtr> &table) {
		for (Param *p : table) {
			if (ParamHash()(p->name_str(), name)) {
				std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'", AppUtilities::GetApplicationName(), name, name);
				throw std::logic_error(s);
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
  std::string_view name, std::string_view comment, ParamState state, const type::TheEventHandlers& userdef_handlers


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
	Result<FloatParam> SurplusParamsVector::add(const float value, THE_4_HANDLERS_PROTO_4_SURPLUS(FloatParam)) {
		FloatParam *param = new FloatParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<StringParam> SurplusParamsVector::add(const std::string &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam)) {
		StringParam *param = new StringParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<IntSetParam> SurplusParamsVector::add(const std::vector<int> value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntSetParam)) {
		IntSetParam *param = new IntSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<BoolSetParam> SurplusParamsVector::add(const std::vector<bool> value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolSetParam)) {
		BoolSetParam *param = new BoolSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<DoubleSetParam> SurplusParamsVector::add(const std::vector<double> value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleSetParam)) {
		DoubleSetParam *param = new DoubleSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<FloatSetParam> SurplusParamsVector::add(const std::vector<float> value, THE_4_HANDLERS_PROTO_4_SURPLUS(FloatSetParam)) {
		FloatSetParam *param = new FloatSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<StringSetParam> SurplusParamsVector::add(const std::vector<std::string> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam)) {
		StringSetParam *param = new StringSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}

	Result<StringParam> SurplusParamsVector::add(const char *value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringParam)) {
		StringParam *param = new StringParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}


#if 01
	// if we give these the same add() interface, we'll get a confused compiler:
	//     error C2668: 'parameters::SurplusParamsVector::add': ambiguous call to overloaded function
	// hence we provide *specific* add_{ui}() methods instead:
	Result<Int8Param> SurplusParamsVector::add_i(const int8_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int8Param)) {
		Int8Param *param = new Int8Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<Int16Param> SurplusParamsVector::add_i(const int16_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int16Param)) {
		Int16Param *param = new Int16Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<Int32Param> SurplusParamsVector::add_i(const int32_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int32Param)) {
		Int32Param *param = new Int32Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<Int64Param> SurplusParamsVector::add_i(const int64_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(Int64Param)) {
		Int64Param *param = new Int64Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}

	Result<UInt8Param> SurplusParamsVector::add_ui(const uint8_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt8Param))	{
		UInt8Param *param = new UInt8Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<UInt16Param> SurplusParamsVector::add_ui(const uint16_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt16Param)) {
		UInt16Param *param = new UInt16Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<UInt32Param> SurplusParamsVector::add_ui(const uint32_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt32Param)) {
		UInt32Param *param = new UInt32Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<UInt64Param> SurplusParamsVector::add_ui(const uint64_t value, THE_4_HANDLERS_PROTO_4_SURPLUS(UInt64Param)) {
		UInt64Param *param = new UInt64Param(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
#endif

#if 01
	Result<IntSetParam> SurplusParamsVector::add_vs(const std::initializer_list<int> value, THE_4_HANDLERS_PROTO_4_SURPLUS(IntSetParam)) {
		IntSetParam *param = new IntSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<BoolSetParam> SurplusParamsVector::add_vs(const std::initializer_list<bool> value, THE_4_HANDLERS_PROTO_4_SURPLUS(BoolSetParam)) {
		BoolSetParam *param = new BoolSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<DoubleSetParam> SurplusParamsVector::add_vs(const std::initializer_list<double> value, THE_4_HANDLERS_PROTO_4_SURPLUS(DoubleSetParam)) {
		DoubleSetParam *param = new DoubleSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
	Result<FloatSetParam> SurplusParamsVector::add_vs(const std::initializer_list<float> value, THE_4_HANDLERS_PROTO_4_SURPLUS(FloatSetParam)) {
		FloatSetParam *param = new FloatSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}

	Result<StringSetParam> SurplusParamsVector::add_ss(const std::initializer_list<std::string> &value, THE_4_HANDLERS_PROTO_4_SURPLUS(StringSetParam)) {
		StringSetParam *param = new StringSetParam(value, name, comment, *this, state, userdef_handlers);
		add(param);
		return param;
	}
#endif

	Result<Param> SurplusParamsVector::add(ParamType type, const std::string &value, std::string_view name, std::string_view comment, ParamState state) {
		throw std::exception("not supported");
	}
	Result<Param> SurplusParamsVector::add(ParamType type, const char *value, std::string_view name, std::string_view comment, ParamState state) {
		throw std::exception("not supported");
	}

	void SurplusParamsVector::add(ParamPtr param_ref) {
		ParamsVector::add(param_ref);
	}
	void SurplusParamsVector::add(std::initializer_list<ParamPtr> vecs) {
		ParamsVector::add(vecs);
	}

} // namespace tesseract
