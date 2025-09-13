//
// {fmt} formatters for the major enums
//

#include <parameters/parameter_class_fundamentals.h>
#include <cstdint>
#include <string>
#include <cassert>

#include <format>


namespace parameters {

	static inline std::string format_paramtype_base_as(unsigned int t) {
		assert((t & ~ANY_TYPE_PARAM) == 0);
		switch (t) {
		default:
			return fmt::format("UNIDENTIFIED_PARAM_{:04x}", t);

		case UNKNOWN_PARAM:
			return "UNKNOWN_PARAM"; // 0

		case INT_PARAM:
			return "INT_PARAM"; // 0x0001,            // 32-bit signed integer

		case BOOL_PARAM:
			return "BOOL_PARAM"; // 0x0002,

		case DOUBLE_PARAM:
			return "DOUBLE_PARAM"; // 0x0004,

		case STRING_PARAM:
			return "STRING_PARAM"; // 0x0008,

		case CUSTOM_PARAM:
			return "CUSTOM_PARAM"; // 0x0010, // a yet-unspecified type: provided as an advanced-use generic parameter value storage container for when the other, basic, value types do not suffice in userland code. The tesseract core does not employ this value type anywhere: we do have compound paramater values, mostly sets of file paths, but those are encoded as *string* value in their parameter value.

		case VECTOR_PARAM:
			return "VECTOR_PARAM"; // 0x0020, // any vector type.

		case INT_SET_PARAM:
			return "INT_SET_PARAM"; // INT_PARAM | VECTOR_PARAM,

		case BOOL_SET_PARAM:
			return "BOOL_SET_PARAM"; // BOOL_PARAM | VECTOR_PARAM,

		case DOUBLE_SET_PARAM:
			return "DOUBLE_SET_PARAM"; // DOUBLE_PARAM | VECTOR_PARAM,

		case STRING_SET_PARAM:
			return "STRING_SET_PARAM"; // STRING_PARAM | VECTOR_PARAM,

		case CUSTOM_SET_PARAM:
			return "CUSTOM_SET_PARAM"; // CUSTOM_PARAM | VECTOR_PARAM, // a yet-unspecified vector type.

		case ANY_TYPE_PARAM:
			return "ANY_TYPE_PARAM"; // 0x03F, // catch-all identifier for the selection/filter functions: there this is used to match *any and all* parameter value types encountered.
		}
	}

	std::string format_as(ParamType t) {
		auto rv = format_paramtype_base_as(t & ANY_TYPE_PARAM);
		unsigned int c = t & ~ANY_TYPE_PARAM;
		if (c != 0) {
			c /= (ANY_TYPE_PARAM + 1); // should optimize to a single shift-right operation as ANY_TYPE_PARAM+1 is a power-of-2.
			rv += fmt::format(":Subtype_{}", c);
		}
		return rv;
	}


	std::string format_as(ParamSetBySourceType t) {
		switch (t) {
		default:
			return fmt::format("UNIDENTIFIED_PARAM_{:04x}", static_cast<unsigned int>(t));

		case PARAM_VALUE_IS_DEFAULT:
			return "PARAM_VALUE_IS_DEFAULT";

		case PARAM_VALUE_IS_RESET:
			return "PARAM_VALUE_IS_RESET";

		case PARAM_VALUE_IS_SET_BY_PRESET:
			return "PARAM_VALUE_IS_SET_BY_PRESET";

		case PARAM_VALUE_IS_SET_BY_CONFIGFILE:
			return "PARAM_VALUE_IS_SET_BY_CONFIGFILE";

		case PARAM_VALUE_IS_SET_BY_COMMANDLINE:
			return "PARAM_VALUE_IS_SET_BY_COMMANDLINE";

		case PARAM_VALUE_IS_SET_BY_ASSIGN:
			return "PARAM_VALUE_IS_SET_BY_ASSIGN";

		case PARAM_VALUE_IS_SET_BY_PARAM:
			return "PARAM_VALUE_IS_SET_BY_PARAM";

		case PARAM_VALUE_IS_SET_BY_APPLICATION:
			return "PARAM_VALUE_IS_SET_BY_APPLICATION";

		case PARAM_VALUE_IS_SET_BY_CORE_RUN:
			return "PARAM_VALUE_IS_SET_BY_CORE_RUN";

		case PARAM_VALUE_IS_SET_BY_SNAPSHOT_REWIND:
			return "PARAM_VALUE_IS_SET_BY_SNAPSHOT_REWIND";
		}
	}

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


} // namespace 
