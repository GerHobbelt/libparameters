
#include <parameters/parameters.h>
//#include <parameters/parameter_classes.h>
//#include <parameters/parameter_sets.h>
//#include <parameters/utilities.h>
//#include <parameters/configreader.h>
//#include <parameters/reportwriter.h>
//#include <parameters/HelperMacros.hpp>
//#include <parameters/CString.hpp>
//#include <parameters/stdioconfigreader.h>
//#include <parameters/stdioreportwriter.h>
//#include <parameters/stringconfigreader.h>
//#include <parameters/stringreportwriter.h>

//#include "internal_helpers.hpp"
//#include "logchannel_helpers.hpp"
//#include "os_platform_helpers.hpp"

#include <string>
#include <format>


namespace parameters {

	std::string format_as(ParamType t) {
		switch (t) {
#define CASE(v)									\
		case v:									\
			return #v

			CASE(UNKNOWN_PARAM);

			// categories (identified by individual bits to make FIND() filter masks easy to implement: just mask the categories by bitmasking):
			CASE(CUSTOM_CATEGORY_PARAM);	// =      0x1000, // any class type that's not a boolean, integer, floating point or string type, nor a vector of any of these: provided as an advanced-use generic parameter value storage container for when the other, basic, value types do not suffice in userland code. The tesseract core does not employ this value type anywhere: we do have compound parameter values, mostly sets of file paths, but those are encoded as *string* value in their parameter value.
			CASE(BOOL_CATEGORY_PARAM);	// =        0x2000,
			CASE(INT_CATEGORY_PARAM);	// =         0x3000, // any integer type.
			CASE(STRING_CATEGORY_PARAM);	// =      0x4000, // any string type (we currently only support one: std::string).
			CASE(IEEE754_FP_CATEGORY_PARAM);	// =  0x5000, // any floating point type.
			CASE(VECTOR_CATEGORY_PARAM);	// =      0x8000, // any vector type.

			// individual specializations; when the "specialization" equals the generic category, then the offset is ONE(1)
			// for offset ZERO(0) denotes 'unknown'/'category-only' in filter mask expressions,
			// e.g. BOOL_PARAM is both a category (in the sense of its use as a filter search mask) and the only known type ("specialization"):
			// a C++ `bool` type -- which we, of course, can also *specifically* search for...
			// IFF there were more boolean-category parameter types, all of these would be dug up when you apply the
			// BOOL_CATEGORY_PARAM *category-only* mask.
			//
			// (See below for more examples and an important corolary note!)
			//
			// Hence `INT_PARAM` is the category INTEGER and the SPECIALIZATION C++ `int`.
			// For more integer specializations, see the next bunch (and note their 'offset' start with +1):
			CASE(INT_PARAM);	// =         0x0001 | INT_CATEGORY_PARAM,
			CASE(INT8_PARAM);	// =        0x0002 | INT_CATEGORY_PARAM,
			CASE(UINT8_PARAM);	// =       0x0003 | INT_CATEGORY_PARAM,
			CASE(INT16_PARAM);	// =       0x0004 | INT_CATEGORY_PARAM,
			CASE(UINT16_PARAM);	// =      0x0005 | INT_CATEGORY_PARAM,
			CASE(INT32_PARAM);	// =       0x0006 | INT_CATEGORY_PARAM,
			CASE(UINT32_PARAM);	// =      0x0007 | INT_CATEGORY_PARAM,
			CASE(INT64_PARAM);	// =       0x0008 | INT_CATEGORY_PARAM,
			CASE(UINT64_PARAM);	// =      0x0009 | INT_CATEGORY_PARAM,
			CASE(CUSTOM_INT_PARAM_1);	// = 0x000A | INT_CATEGORY_PARAM,

			CASE(FLOAT_PARAM);	// =       0x0001 | IEEE754_FP_CATEGORY_PARAM,
			CASE(DOUBLE_PARAM);	// =      0x0002 | IEEE754_FP_CATEGORY_PARAM,
			CASE(CUSTOM_FLOAT_PARAM_1);	// = 0x0003 | IEEE754_FP_CATEGORY_PARAM,

			CASE(BOOL_PARAM);	// =        0x0001 | BOOL_CATEGORY_PARAM,

			CASE(STRING_PARAM);	// =      0x0001 | STRING_CATEGORY_PARAM,
			CASE(WSTRING_PARAM);	// =     0x0002 | STRING_CATEGORY_PARAM,
			CASE(CUSTOM_STRING_PARAM_1);	// = 0x0003 | STRING_CATEGORY_PARAM,

			// the *first* custom type parameter your userland code might wish to introduce. Count up from here, or better yet: use the `CustomParamTypeId(offset)` API provided below.
			CASE(CUSTOM_PARAM_1);	// =    0x0001 | CUSTOM_CATEGORY_PARAM,

			CASE(INT_SET_PARAM);	// =     INT_PARAM | VECTOR_CATEGORY_PARAM,
			CASE(BOOL_SET_PARAM);	// =    BOOL_PARAM | VECTOR_CATEGORY_PARAM,
			CASE(DOUBLE_SET_PARAM);	// =  DOUBLE_PARAM | VECTOR_CATEGORY_PARAM,
			CASE(FLOAT_SET_PARAM);	// =   FLOAT_PARAM | VECTOR_CATEGORY_PARAM,
			CASE(STRING_SET_PARAM);	// =  STRING_PARAM | VECTOR_CATEGORY_PARAM,
			CASE(CUSTOM_SET_PARAM_1);	// =  CUSTOM_PARAM_1 | VECTOR_CATEGORY_PARAM, // a yet-unspecified vector type.

			// catch-all identifier for the selection/filter functions: there this is used to match *any and all* parameter value types encountered.
			CASE(ANY_TYPE_PARAM);	// =    0xFFFF,

			// catch-all identifier for the selection/filter functions: there this is used to match *any* (supported) parameter category.
			// Use this as a starting point to construct other cetegory-oriented filter masks, e.g. `Find(..., ANY_PARAM_CATEGORY & ~CUSTOM_PARAM)`
			// tells us to deliver all known parameters which are **not** any sort of 'custom category' type, hence we accept all booleans, integers,
			// floating point and string type parameters, but nothing else.
			//
			// NOTE: as a corolary of the above bit of filter logic, it mimplies that expressions such as `Find(..., ANY_PARAM_CATEGORY & ~CUSTOM_PARAM)`
			CASE(ANY_PARAM_CATEGORY);	// = 0xF000,

		default:
			break;
		}

		// when we get here, decode the compound ID:
		uint16_t v = t;
		uint16_t cat = v & ANY_PARAM_CATEGORY;
		bool is_vector_cat = !!(cat & VECTOR_CATEGORY_PARAM);
		const char *vector_part = (is_vector_cat ? "VECTOR_" : "");
		cat &= ~VECTOR_CATEGORY_PARAM;
		v &= ~VECTOR_CATEGORY_PARAM;

		switch (cat) {
		case CUSTOM_CATEGORY_PARAM:	// =      0x1000
			v -= CUSTOM_PARAM_1;
			v += 1;
			return std::format("CUSTOM_{}PARAM_{}", vector_part, v);

		case BOOL_CATEGORY_PARAM:	// =        0x2000,
			v -= BOOL_PARAM;
			//v += 1;
			return std::format("CUSTOM_BOOL_{}PARAM_{}", vector_part, v);

		case INT_CATEGORY_PARAM:	// =         0x3000, // any integer type.
			v -= CUSTOM_INT_PARAM_1;
			v += 1;
			return std::format("CUSTOM_INT_{}PARAM_{}", vector_part, v);

		case STRING_CATEGORY_PARAM:	// =      0x4000, // any string type (we currently only support one: std::string).
			v -= CUSTOM_STRING_PARAM_1;
			v += 1;
			return std::format("CUSTOM_STRING_{}PARAM_{}", vector_part, v);

		case IEEE754_FP_CATEGORY_PARAM:	// =  0x5000, // any floating point type.
			v -= CUSTOM_FLOAT_PARAM_1;
			v += 1;
			return std::format("CUSTOM_FLOAT_{}PARAM_{}", vector_part, v);

		default:
			return std::format("UNKNOWN_{}PARAM_x{:04X}", vector_part, v);
		}
	}

}


#if 0 // error C2910: 'fmt::formatter<parameters::ParamType,char,void>::format': cannot be explicitly specialized

namespace fmt {

	template <>
	auto formatter<parameters::ParamType>::format(parameters::ParamType c, format_context &ctx) const -> decltype(ctx.out()) {
		auto out = ctx.out();
		out = std::format_to(out, "[");
		ctx.advance_to(out);

		out = std::formatter<std::string>::format(parameters::format_as(c), ctx);
		ctx.advance_to(out);

		return std::format_to(out, "]");
	}

}

namespace std {

	template <>
	auto formatter<parameters::ParamType>::format(parameters::ParamType c, format_context &ctx) const -> decltype(ctx.out()) {
		auto out = ctx.out();
		out = std::format_to(out, "[");
		ctx.advance_to(out);

		out = std::formatter<std::string>::format(parameters::format_as(c), ctx);
		ctx.advance_to(out);

		return std::format_to(out, "]");
	}

}

#endif


namespace parameters {

	std::string format_as(ValueFetchPurpose t) {
		switch (t) {
		default:
			return fmt::format("UNIDENTIFIED_PARAM_{:04x}", static_cast<unsigned int>(t));

		case VALSTR_PURPOSE_RAW_DATA_4_INSPECT:
			return "VALSTR_PURPOSE_RAW_DATA_4_INSPECT";

		case VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY:
			return "VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY";

		case VALSTR_PURPOSE_DATA_4_USE:
			return "VALSTR_PURPOSE_DATA_4_USE";

		case VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT:
			return "VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT";

		case VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY:
			return "VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY";

		case VALSTR_PURPOSE_TYPE_INFO_4_INSPECT:
			return "VALSTR_PURPOSE_TYPE_INFO_4_INSPECT";

		case VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
			return "VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY";
		}
	}

}
