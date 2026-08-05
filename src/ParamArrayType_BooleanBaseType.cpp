
#include <parameters/parameters.h>

#include "internal_helpers.hpp"
#include "logchannel_helpers.hpp"
#include "os_platform_helpers.hpp"

#include <cassert>

namespace parameters {

#include <parameters/sourceref_defstart.h>

	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// BoolSetParam
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	// TODO
	
	void BoolSetParam_ParamOnModifyFunction(BoolSetParam &target, const std::vector<bool> &old_value, std::vector<bool> &new_value, const std::vector<bool> &default_value) {
		// nothing to do
		return;
	}

	void BoolSetParam_ParamOnParseFunction(BoolSetParam &target, std::vector<bool> &new_value, const std::string &source_value_str, unsigned int &pos) {
		const BasicVectorParamParseAssistant &assistant = target.get_assistant();

		// create a modifiable copy of the `source_value_str`; we use a small-strings optimization approach similar to std::string internally.
		const char *svs = source_value_str.c_str();
		const int MAX_SMALLSIZE = 1022;
		char small_buf[MAX_SMALLSIZE + 2];
		const auto slen = strlen(svs);
		char *vs;
		// the std::unique_ptr ensures this heap space is properly released at end of scope, no matter what happens next in this code.
		std::unique_ptr<char> vs_dropper;
		if (slen <= MAX_SMALLSIZE) {
			vs = small_buf;
		} else {
			vs_dropper.reset(new char[slen + 2]);
			vs = vs_dropper.get();
		}
		// The value string will have a NUL sentinel at both ends while we process it.
		// This helps simplify and speed up the suffix checks below.
		*vs++ = 0;
		strcpy(vs, svs);
		assert(vs[slen] == 0);

		// start parsing: `vs` points 1 NUL sentinel past the start of the allocated buffer space.

		// skip leading whitespace and any prefix:
		char *s = vs;
		while (isspace(*s))
			s++;
		bool has_display_prefix = false;
		const char *prefix = assistant.fmt_display_prefix.c_str();
		auto prefix_len = strlen(prefix);
		if (prefix_len && 0 == strncmp(s, prefix, prefix_len)) {
			s += prefix_len;
			while (isspace(*s))
				s++;
			has_display_prefix = true;
		} else {
			prefix = assistant.fmt_data_prefix.c_str();
			prefix_len = strlen(prefix);
			if (prefix_len && 0 == strncmp(s, prefix, prefix_len)) {
				s += prefix_len;
				while (isspace(*s))
					s++;
			}
		}
		// plug in a new before-start sentinel!
		// (We can do this safely as we allocated buffer space for this extra sentinel *and* started above by effectively writing a NUL sentinel at string position/index -1!)
		s[-1] = 0;

		// now perform the mirror action by checking and skipping any trailing whitespace and suffix!
		// (When the source string doesn't contain anything else, this code still works great for it will hit the *start sentinnel*!)
		char *e = s + strlen(s) - 1;
		while (isspace(*e))
			e--;
		// plug in a new sentinel!
		*++e = 0;

		const char *suffix = has_display_prefix ? assistant.fmt_display_postfix.c_str() : assistant.fmt_data_postfix.c_str();
		auto suffix_len = strlen(suffix);
		e -= suffix_len;
		if (suffix_len && e >= s && 0 == strcmp(e, suffix)) {
			e--;
			while (isspace(*e))
				e--;
			e++;

			// plug in a new sentinel!
			e[0] = 0;
		} else {
			e += suffix_len;
		}

		// now `s` points at the first value in the input string and `e` points at the end sentinel, just beyond the last value in the input string.
		assert(s == e ? *s == 0 : *s != 0);
		new_value.clear();
		const char *delimiters = assistant.parse_separators.c_str();
		while (s < e) {
			// leading whitespace removal; only relevant for the 2nd element and beyond as we already stripped leading whitespace for the first element in the prefix-skipping code above.
			while (isspace(*s))
				s++;
			auto n = strcspn(s, delimiters);
			char *ele = s + n;
			// plug in a new end-of-element sentinel!
			*ele++ = 0;
			if (n) {
				// there's actual content here, so we can expect trailing whitespace to follow it: trim it.
				char *we = ele - 2;
				while (isspace(*we))
					we--;
				we++;
				// plug in a new end-of-element sentinel!
				*we = 0;
			}
			// we DO NOT accept empty (string) element values!
			if (*s) {
				// IntParam_ParamOnParseFunction(...) derivative chunk, parsing a single integer:
				char *endptr = nullptr;
				// https://stackoverflow.com/questions/25315191/need-to-clean-up-errno-before-calling-function-then-checking-errno?rq=3
				clear_errno();
				// We accept decimal, hex and octal numbers here, not just the ubiquitous 0, 1 and -1. `+5` also implies TRUE as far as we are concerned. We are tolerant on our input here, not pedantic, *by design*.
				// However, we do restrict our values to the 32-bit signed range: this is picked for the tolerated numeric value range as that equals the IntPAram (int32_t) one, but granted: this range restriction is
				// a matter of taste and arguably arbitrary. We've pondered limiting the accepted numerical values to the range of an int8_t (-128 .. + 127) but the ulterior goal here is to stay as close to the int32_t
				// IntParam value parser code as possible, so int32_t range it is....
				auto parsed_value = strtol(s, &endptr, 10);
				using ParsedValueType = decltype(parsed_value);
				auto ec = errno;
				bool val = bool(parsed_value);
				bool good = (endptr != nullptr && ec == E_OK);
				std::string errmsg;
				if (good) {
					// check to make sure the tail is legal: all whitespace has been stripped already, so the tail must be empty!
					// This also takes care of utter parse failure (when not already signaled via `errno`) when strtol() returns 0 and sets `endptr == s`.
					good = (*endptr == '\0');

					// check if our parsed value is out of legal range: we check the type conversion as that is faster than checking against [INT32_MIN, INT32_MAX].
					if (ParsedValueType(val) != parsed_value && ec == E_OK) {
						good = false;
						ec = ERANGE;
					}
				} else {
					// failed to parse boolean value as numeric value (zero, non-zero). Try to parse as a word (true/false) or symbol (+/-) instead.
					switch (tolower(s[0])) {
					case 't':
						// true; only valid when a single char or word:
						// (and, yes, we are very lenient: if some Smart Alec enters "Tamagotchi" as a value here, we consider that a valid equivalent to TRUE. Tolerant *by design*.)
						good = is_single_word(s);
						val = 1;
						break;

					case 'f':
						// false; only valid when a single char or word:
						// (and, yes, we are very lenient again: if some Smart Alec enters "Favela" as a value here, we consider that a valid equivalent to FALSE. Tolerant *by design*. Bite me.)
						good = is_single_word(s);
						val = 0;
						break;

					case 'y':
					case 'j':
						// yes / ja; only valid when a single char or word:
						good = is_single_word(s);
						val = 1;
						break;

					case 'n':
						// no; only valid when a single char or word:
						good = is_single_word(s);
						val = 0;
						break;

					case 'x':
					case '+':
						// on; only valid when alone:
						good = is_optional_whitespace(s + 1);
						val = 1;
						break;

					case '-':
					case '.':
						// off; only valid when alone:
						good = is_optional_whitespace(s + 1);
						val = 0;
						break;

					default:
						// we reject everything else as not-a-boolean-value.
						good = false;
						break;
					}

					if (!endptr)
						endptr = s;
				}

				if (!good) {
					[[unlikely]];
					pos = endptr - vs;

					// produce a sensible snippet of this element plus what follows...
					//
					// Don't use `pos` as that one points half-way into the current element, at the start of the error.
					// We however want to show the overarching 'element plus 'tail', including the current element,
					// which failed to parse.
					std::string tailstr(svs + (s - vs));
					// sane heuristic for a tail? say... 40 characters, tops?
					if (tailstr.size() > 40) {
						tailstr.resize(40 - 18);
						tailstr += " ...(continued)...";
					}

					target.fault();
					if (ec != E_OK) {
						if (ec == ERANGE) {
							errmsg = fmt::format("the parser stopped at item #{} (\"{}\") and reported an integer value overflow (ERANGE); we accept decimal values between {} and {}.", new_value.size(), tailstr, std::numeric_limits<bool>::min(), std::numeric_limits<bool>::max());
						} else {
							errmsg = fmt::format("the parser stopped at item #{} (\"{}\") and reported \"{}\" (errno: {})", new_value.size(), tailstr, strerror(ec), ec);
						}
					} else if (endptr > vs) {
						errmsg = fmt::format("the parser stopped early at item #{} (\"{}\"): the tail end (\"{}\") of the element value string remains", new_value.size(), tailstr, endptr);
					} else {
						errmsg = fmt::format("the parser was unable to parse anything at all at item #{} (\"{}\")", new_value.size(), tailstr);
					}
					diagnostics_error(std::format("ERROR: error parsing {} parameter '{}' value (\"{}\") to {}; {}. The parameter value will not be adjusted: the preset value ({}) will be used instead.\n", AppUtilities::GetApplicationName(), target.name_str(), source_value_str, target.value_type_str(), errmsg, target.formatted_value_str()));

					return; // Note: vs_dropper will take care of our heap-allocated scratch buffer for us.
				}

				new_value.push_back(val);
			}
			s = ele;
		}
		// All done, no boogers.
		pos = slen;
	}

	void BoolSetParam_ParamOnVectorParseFunction(BoolSetParam &target, std::vector<bool> &new_value, const std::vector<std::string_view> &source_value_str, unsigned int &pos, unsigned int &idx) {
		auto v = source_value_str[idx];
		std::string v_str{v.data(), v.size()};
		BoolSetParam_ParamOnParseFunction(target, new_value, v_str, pos);
	}

	static inline std::string fmt_stringset_vector(const std::vector<bool> &value, const char *prefix, const char *suffix, const char *separator) {
		std::string rv;
		rv = prefix;
		for (bool elem : value) {
#if 0
			rv += std::to_string(elem);
#else
			rv += fmt::format("{}", elem);
#endif
			rv += separator;
		}
		if (value.size()) {
			// we pushed one separator too many: roll back
			for (size_t i = 0, en = strlen(separator); i < en; i++) {
				(void)rv.pop_back();
			}
		}
		rv += suffix;
		return rv;
	}

	std::string BoolSetParam_ParamOnFormatFunction(const BoolSetParam &source, const std::vector<bool> &value, const std::vector<bool> &default_value, ValueFetchPurpose purpose) {
		const BasicVectorParamParseAssistant &assistant = source.get_assistant();
		switch (purpose) {
			// Fetches the (raw, parseble for re-use via set_value()) value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DATA_4_INSPECT:
			// Fetches the (raw, parseble for re-use via set_value() or storing to serialized text data format files) value of the param as a string.
			//
			// NOTE: The part where the documentation says this variant MUST update the parameter usage statistics is
			// handled by the Param class code itself; no need for this callback to handle that part of the deal.
		case ValueFetchPurpose::VALSTR_PURPOSE_DATA_4_USE:
			return fmt_stringset_vector(value, assistant.fmt_data_prefix.c_str(), assistant.fmt_data_postfix.c_str(), assistant.fmt_data_separator.c_str());

			// Fetches the (formatted for print/display) value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DATA_FORMATTED_4_DISPLAY:
			return fmt_stringset_vector(value, assistant.fmt_display_prefix.c_str(), assistant.fmt_display_postfix.c_str(), assistant.fmt_display_separator.c_str());

			// Fetches the (raw, parseble for re-use via set_value()) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_RAW_DEFAULT_DATA_4_INSPECT:
			return fmt_stringset_vector(default_value, assistant.fmt_data_prefix.c_str(), assistant.fmt_data_postfix.c_str(), assistant.fmt_data_separator.c_str());

			// Fetches the (formatted for print/display) default value of the param as a string.
		case ValueFetchPurpose::VALSTR_PURPOSE_DEFAULT_DATA_FORMATTED_4_DISPLAY:
			return fmt_stringset_vector(default_value, assistant.fmt_display_prefix.c_str(), assistant.fmt_display_postfix.c_str(), assistant.fmt_display_separator.c_str());

			// Return string representing the type of the parameter value, e.g. "integer".
		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_INSPECT:
			return "BoolArray";

		case ValueFetchPurpose::VALSTR_PURPOSE_TYPE_INFO_4_DISPLAY:
			return "set of booleans";

		default:
			assert(0);
			return {};
		}
	}

	template<>
	const BoolSetParam::TheEventHandlers BoolSetParam::getTheDefaultEventHandlers() {
		return {
				.on_modify_f = BoolSetParam_ParamOnModifyFunction,
				.on_parse_f = BoolSetParam_ParamOnParseFunction,
				.on_vec_parse_f = BoolSetParam_ParamOnVectorParseFunction,
				.on_format_f = BoolSetParam_ParamOnFormatFunction
		};
	}

#if 0
	std::string BoolSetParam::formatted_value_str() const {
		std::string rv = "\u00AB";
		rv += value_;
		rv += "\u00BB";
		return std::move(rv);
	}
#endif

#include <parameters/sourceref_defend.h>

} // namespace tesseract
