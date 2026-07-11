
#include <parameters/parameters.h>

#include "internal_helpers.hpp"

#include <map>
#include <format>

namespace parameters {

	using Dictionary = std::map<std::string, uint32_t>;

	static Dictionary *dict = nullptr;

	void log_dbg_hit(int line, const char *func, const char *srcfile)
	{
		const char *p = strrchr(srcfile, '/');
		if (!p) {
			p = strrchr(srcfile, '\\');
		}
		if (p) {
			p++;
		}
		std::string key = std::format("{}:{}:{}", p, func, line);

		// prevent crash in the std::map access code while the DLL or EXE is still initializing OR is far down the exit/termination phase...
		if (!dict)
			dict = new Dictionary();

		if (!dict->contains(key))
			dict->insert({key, 0});
		(*dict)[key]++;
	}

	void log_dbg_hit(int line, const char *func, const char *srcfile, const char *message)
	{
		const char *p = strrchr(srcfile, '/');
		if (!p) {
			p = strrchr(srcfile, '\\');
		}
		if (p) {
			p++;
		}
		std::string key = std::format("{}:{}:{}", p, func, line);

		// prevent crash in the std::map access code while the DLL or EXE is still initializing OR is far down the exit/termination phase...
		if (!dict)
			dict = new Dictionary();

		if (!dict->contains(key))
			dict->insert({key, 0});
		(*dict)[key]++;
	}

} // namespace tesseract


