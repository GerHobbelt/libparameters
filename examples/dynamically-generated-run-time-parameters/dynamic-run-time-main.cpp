
// showcase using parameters which are generated dynamically at runtime: these may be local
// (rather than global) parameters which consequently have shorter lifespan than their
// global brethren.

#ifdef CLI11_SINGLE_FILE
#include "CLI11.hpp"
#else
#include "CLI/CLI.hpp"
#endif


#include <parameters/parameters.h>

#include "monolithic_examples.h"

#include <iostream>
#include <format>

using namespace parameters;

static ParamsVector &ParamsManager(void) {
	static ParamsVector global_params("dynamic-declare"); // static auto-inits at startup
	return global_params;
}


#if defined(BUILD_MONOLITHIC)
#define main param_dynamic_runtime_generated_example_main
#endif

extern "C"
int main(int argc, const char **argv) {
	if (argc < 3) {
show_help:
		std::cerr << R"info(
arguments: <spec> <value>...

Where:
<spec>     a series of letters, each identifying yet another one of the values:

           s: string
           i: integer
           d: floating point (C double type)
           b: boolean

Example:

app.exe  sibds hello 42 Y 3.1415 "world! (A longer message will follow maybe later.)"

)info";
		return EXIT_FAILURE;
	}

	std::string_view spec = argv[1];
	if (spec.size() != argc - 2) {
		std::cerr << std::format("ERROR: not enough value arguments specified: expected {} (instead of {}) values for the SPEC string '{}'.\n\n\n", spec.size(), argc - 2, spec);
		goto show_help;
	}

	SurplusParamsVector vecA("dynamics A");
	SurplusParamsVector vecB("dynamics B");

	{
		std::vector<IntParam *> int_vars;
		std::vector<BoolParam *> flg_vars;
		std::vector<DoubleParam *> dbl_vars;
		std::vector<StringParam *> str_vars;

		for (int i = 1; i - 1 < spec.size(); i++) {
			auto item_spec = spec[i - 1];
			ParamType typ = ParamType::STRING_PARAM;
			switch (item_spec) {
			case 'i':
				typ = ParamType::INT_PARAM;
				break;

			case 'd':
				typ = ParamType::DOUBLE_PARAM;
				break;

			case 'b':
				typ = ParamType::BOOL_PARAM;
				break;

			case 's':
				typ = ParamType::STRING_PARAM;
				break;

			default:
				break;
			}
			std::string varname = std::format("var_{}_{}", item_spec, i);
			auto value = argv[1 + i];
			// auto [p, err] = vecA.add(typ, value, varname.c_str(), "<nothing>");
			// ^^^^^^^^^^^^^ structured binding (https://en.cppreference.com/w/cpp/language/structured_binding.html) doesn't work with non-public struct data members.
			auto ref = vecA.add(typ, value, varname.c_str(), "<nothing>");
			auto* p = ref.get();
			auto err = ref.error_msg();
			switch (typ) {
			case ParamType::INT_PARAM:
			{
				IntParam &ivr = p->cast_as<IntParam>();
				int_vars.push_back(&ivr);
				auto ref = vecB.add(ivr.value(), varname.c_str(), "<nothing>");
				int_vars.push_back(ref.get());
			}
				break;

			case ParamType::BOOL_PARAM:
			{
				BoolParam &ivr = p->cast_as<BoolParam>();
				flg_vars.push_back(&ivr);
				auto ref = vecB.add(ivr.value(), varname.c_str(), "<nothing>");
				flg_vars.push_back(ref.get());
			}
				break;

			case ParamType::DOUBLE_PARAM:
			{
				DoubleParam &ivr = p->cast_as<DoubleParam>();
				dbl_vars.push_back(&ivr);
				auto ref = vecB.add(ivr.value(), varname.c_str(), "<nothing>");
				dbl_vars.push_back(ref.get());
			}
				break;

			case ParamType::STRING_PARAM:
			{
				StringParam &ivr = p->cast_as<StringParam>();
				str_vars.push_back(&ivr);
				auto ref = vecB.add(ivr.value(), varname.c_str(), "<nothing>");
				str_vars.push_back(ref.get());
			}
				break;

			default:
				assert(false && "Should never get here");
				break;
			}
		}

		std::vector<Param *> all_vars;
		for (auto v : int_vars) {
			all_vars.push_back(v);
		}
		for (auto v : flg_vars) {
			all_vars.push_back(v);
		}
		for (auto v : dbl_vars) {
			all_vars.push_back(v);
		}
		for (auto v : str_vars) {
			all_vars.push_back(v);
		}

		ParamsVectorSet collective({&vecA, &vecB});

		// no update/access all the variables through various inroads:
		auto list = collective.as_list();
		auto non_owning_vec = collective.flattened_copy();

		for (auto v : non_owning_vec.as_list()) {
			auto iv = v->as_ptr<IntParam>();
			if (iv) {
				IntParam &ivar = *iv;
				ivar.set_raw_value(ivar.value() + 1);
			}
		}

		for (auto v : non_owning_vec.as_list()) {
			std::string val = v->raw_value_str();
			val += "7";
			v->parse_value(val);
		}

		for (auto v : vecA.as_list()) {
			std::string val = v->raw_value_str();
			val += "7";
			v->parse_value(val);
		}

		for (auto v : list) {
			std::cout << std::format("Parameter:  {} [{}] = {}  (from default: {})\n", v->name_str(), v->value_type_str(), v->raw_value_str(), v->raw_default_value_str());
		}

		// vecA and vecB are the owning parameter vectors, so destroying any other references to them should be safe: autodestruct now...
	}

	{
		ParamsVectorSet collective({&vecA, &vecB});
		for (auto v : collective.as_list()) {
			std::cout << std::format("RECHECK: Parameter:  {} [{}] = {}  (from default: {})\n", v->name_str(), v->value_type_str(), v->raw_value_str(), v->raw_default_value_str());
		}
	}

	return 0;
}
