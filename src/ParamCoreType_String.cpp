
#include <parameters/parameters.h>

#include <parameters/impl/internal_helpers.h>


namespace parameters {

#include <parameters/sourceref_defstart.h>

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// StringParam
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	void StringParam_ParamOnModifyFunction(StringParam &target, const std::string &old_value, std::string &new_value, const std::string &default_value) {
		// nothing to do
		return;
	}

	void StringParam_ParamOnParseFunction(StringParam &target, std::string &new_value, const std::string &source_value_str, unsigned int &pos) {
		// we accept anything for a string parameter!
		new_value = source_value_str;
		pos = source_value_str.size();
	}

	static const char *control_char_identifiers[' '] = {
		"[NUL]", // NUL	0x00		/* ^@     null character */
		//"[EOS]", // EOS	0x00		/*        end of string */
		"[SOH]", // SOH	0x01		/* ^A     start of heading */
		"[STX]", // STX	0x02		/* ^B     start of text */
		"[ETX]", // ETX	0x03		/* ^C     end of text */
		"[EOT]", // EOT	0x04		/* ^D     end of transmission */
		"[ENQ]", // ENQ	0x05		/* ^E     enquiry */
		"[ACK]", // ACK	0x06		/* ^F     acknowledge */
		"[BEL]", // BEL	0x07		/* ^G  \a bell / alert */
		"[BS]", // BS	0x08		/* ^H  \b backspace */
		"[HT]", // HT	0x09		/* ^I  \t horizontal tab */
		"[LF]", // LF	0x0a		/* ^J  \n newline / line feed */
		//"[NL]", // NL	'\n'        
		"[VT]", // VT	0x0b		/* ^K  \v vertical tab */
		"[FF]", // FF	0x0c		/* ^L  \f form feed */
		"[CR]", // CR	0x0d		/* ^M  \r carriage return */
		"[SO]", // SO	0x0e		/* ^N     shift out / dim */
		"[SI]", // SI	0x0f		/* ^O     shift in / bright */
		"[DLE]", // DLE	0x10		/* ^P     data link escape */
		"[DC1]", // DC1	0x11		/* ^Q     device control 1 */
		//"[XON]", // XON	DC1         /*        resume */
		"[DC2]", // DC2	0x12		/* ^R     device control 2 */
		"[DC3]", // DC3	0x13		/* ^S     device control 3 */
		//"[XOFF]", // XOFF	DC3     /*        pause */
		"[DC4]", // DC4	0x14		/* ^T     device control 4 */
		"[NAK]", // NAK	0x15		/* ^U     negative acknowledge */
		"[SYN]", // SYN	0x16		/* ^V     synchronous idle / queue flush */
		"[ETB]", // ETB	0x17		/* ^W     end of transmitted block */
		"[CAN]", // CAN	0x18		/* ^X     cancel */
		"[EM]", // EM	0x19		/* ^Y     end of medium / cursor home */
		"[SUB]", // SUB	0x1a		/* ^Z     substitute */
		"[ESC]", // ESC	0x1b		/* ^[     escape */
		"[FS]", // FS	0x1c		/* ^\     file separator */
		"[GS]", // GS	0x1d		/* ^]     group separator */
		"[RS]", // RS	0x1e		/* ^^     record separator */
		"[US]", // US	0x1f		/* ^_     unit separator */
		//"[SP]", // SP	0x20		/* space */
		//"[DEL]", // DEL	0x7f		/* DEL    delete */
	};

	static std::string format_string_4_display(const std::string &value, bool allow_multiline = false) {
		// wrap the string in quotes; escape quotes when these occur in the string value itself
		// and state that the string is *empty* when it is.
		if (value.empty())
			return "(empty)";
		const bool has_multiline = value.contains('\n');
		if (!allow_multiline) {
			std::string rv{};
			rv.reserve(value.size() + 5);
			rv += '"';
			for (unsigned int i = 0, l = value.size(); i < l; i++) {
				unsigned char ch = value[i];
				if (ch >= ' ' && ch < 127) {
					rv += ch;
				} else if (ch < ' ') {
					// use ascii table to produce legible control chars
					rv += control_char_identifiers[ch];
				} else if (ch == 127) {
					rv += "[DEL]";         // DEL	0x7f		/* DEL    delete */
				} else if (ch == '"') {
					rv += "\"\"";          // escape quote in string by doubling it.
				} else {
					// treat as UTF8 byte: copy directly
					rv += ch;
				}
			}
			rv += '"';
			return rv;
		}
		else {
			// multiline format: no quotes, just a plain copy
			return value;
		}
	}

	std::string StringParam_ParamOnFormatFunction(const StringParam &source, const std::string &value, const std::string &default_value, ValueFetchPurpose purpose) {
		switch (purpose) {
			// Fetches the (raw, parseble for re-use via set_value()) value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DATA_4_INSPECT:
			// Fetches the (raw, parseble for re-use via set_value() or storing to serialized text data format files) value of the param as a string.
			//
			// NOTE: The part where the documentation says this variant MUST update the parameter usage statistics is
			// handled by the Param class code itself; no need for this callback to handle that part of the deal.
		case ValueFetchPurpose::VALSTR_PURPOSE_DATA_4_USE:
			return value;

			// Fetches the (formatted for print/display) value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY:
			return format_string_4_display(value);

			// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT:
			return default_value;

			// Fetches the (formatted for print/display) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY:
			return format_string_4_display(value);

			// Return string representing the type of the parameter value, e.g. "integer".
		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_INSPECT:
		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
			return "string";

		default:
			assert(0);
			return {};
		}
	}

	template<>
	const StringParam::TheEventHandlers StringParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = StringParam_ParamOnModifyFunction,
				.on_parse_f = StringParam_ParamOnParseFunction,
				.on_format_f = StringParam_ParamOnFormatFunction
		};
	}


#include <parameters/sourceref_defend.h>

} // namespace tesseract
