
#include <parameters/parameters.h>

#include "internal_helpers.hpp"

#include <map>
#include <format>

namespace parameters {

	static std::map<std::string, uint32_t> dict{};

	void log_dbg_hit(int line, const char *func, const char *srcfile)
	{
		const char *p = strrchr(srcfile, '/');
		if (!p) {
			p = strrchr(srcfile, '\\');
		}
		std::string key = std::format("{}:{}:{}", p, func, line);

		dict[key]++;
	}

	void log_dbg_hit(int line, const char *func, const char *srcfile, const char *message)
	{
		const char *p = strrchr(srcfile, '/');
		if (!p) {
			p = strrchr(srcfile, '\\');
		}
		std::string key = std::format("{}:{}:{}", p, func, line);

		dict[key]++;
	}

} // namespace tesseract


