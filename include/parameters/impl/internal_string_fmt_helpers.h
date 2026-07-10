
#ifndef _LIB_PARAMS_IMPL_STRING_FMT_HELPERS_H_
#define _LIB_PARAMS_IMPL_STRING_FMT_HELPERS_H_

#include <parameters/dll_export_helper.h>

#include <cassert>
#include <cstdint>
#include <string>

namespace parameters {

	static inline std::string mk_quoted_string(const std::string &str, char quote = '"') {
		if (!quote) {
			return str;
		}
		std::string dst;
		dst.reserve(str.length() + 4);
		dst += quote;
		auto pos = str.find_first_of(quote);
		decltype(pos) offset = 0;
		while (pos != std::string::npos) {
			if (pos > offset) {
				dst.append(str, offset, pos - offset);
			}
			dst += quote;
			dst += quote;
			offset = pos + 1;
			pos = str.find_first_of(quote, offset);
		}
		
		pos = str.length();
		if (pos > offset) {
			dst.append(str, offset, pos - offset);
		}
		dst += quote;
		return dst;
	}

}   // namespace

#endif
