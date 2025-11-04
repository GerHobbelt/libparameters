
#pragma once

#include <libassert/assert.h>		// we use libassert for our assertions

#include <fmt/base.h>
#include <fmt/format.h>

#include <spdlog/spdlog.h>

#include <ghc/fs_std.hpp>  // namespace fs = std::filesystem;   or   namespace fs = ghc::filesystem;

#include <climits> // for INT_MIN, INT_MAX
#include <cmath>   // for NAN, std::isnan
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <locale>  // for std::locale::classic
#include <sstream> // for std::stringstream
#include <functional>
#include <exception>
#include <cctype>  // for std::toupper
#include <type_traits>
#include <cerrno>
#include <cstdint>
#include <string>
#include <vector>
#include <variant>
#include <unordered_map>
#include <memory>
#include <algorithm>


#ifdef _WIN32
#define NOMINMAX
#  include <windows.h>
#  define strcasecmp _stricmp
#  define strncasecmp _strnicmp
#else
#  include <strings.h>
#endif


#ifndef E_OK
#define E_OK 0
#endif



namespace parameters {

	static inline bool strieq(const char *s1, const char *s2) {
		return strcasecmp(s1, s2) == 0;
	}

	static inline bool SafeAtoi(const char* str, int* val) {
		char* endptr = nullptr;
		*val = strtol(str, &endptr, 10);
		return endptr != nullptr && *endptr == '\0';
	}

	template <typename T>
	static inline bool is_legal_fpval(T val) {
		static_assert(std::is_floating_point_v<T>, "argument type must be float or double");
		return !std::isnan(val) &&
			val != HUGE_VAL && val != -HUGE_VAL &&
			val >= std::numeric_limits<T>::min() && val <= std::numeric_limits<T>::max();
	}

	static inline bool is_single_word(const char* s) {
		if (!*s)
			return false;
		while (isalpha(*s))
			s++;
		while (isspace(*s))
			s++;
		return (!*s); // string must be at the end now...
	}

	static inline bool is_optional_whitespace(const char* s) {
		if (!*s)
			return false;
		while (isspace(*s))
			s++;
		return (!*s); // string must be at the end now...
	}

	static inline void clear_errno(void) {
		// https://stackoverflow.com/questions/25315191/need-to-clean-up-errno-before-calling-function-then-checking-errno?rq=3
#if defined(_MSC_VER)
		_set_errno(E_OK);
#else
		errno = E_OK;
#endif
	}

	static const char *safe_strdup(const char *str) {
		const char *rv = strdup(str ? str : "");
		if (!rv) {
			throw std::bad_alloc();
		}
		return rv;
	}

}   // namespace

