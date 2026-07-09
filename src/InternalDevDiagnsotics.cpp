
#include <parameters/parameters.h>

#include "internal_helpers.hpp"

#include <map>
#include <format>

namespace parameters {

	static std::map<std::string, uint32_t> dict{};
#if defined(PARAMETERS_DYNAMICLIB)
	static volatile bool anti_crash_for_MSWin{false};

	extern "C" void log_dbg_set_anti_crash_for_MSWin(int state) {
		anti_crash_for_MSWin = !!state;
	}
#else
	constexpr static bool anti_crash_for_MSWin{true};
#endif

	void log_dbg_hit(int line, const char *func, const char *srcfile)
	{
		const char *p = strrchr(srcfile, '/');
		if (!p) {
			p = strrchr(srcfile, '\\');
		}
		std::string key = std::format("{}:{}:{}", p, func, line);

		// prevent crash in the std::map access code while the DLL or EXE is still initializing OR is far down the exit/termination phase...
		if (!anti_crash_for_MSWin)
			return;

		if (!dict.contains(key))
			dict.insert({key, 0});
		dict[key]++;
	}

	void log_dbg_hit(int line, const char *func, const char *srcfile, const char *message)
	{
		const char *p = strrchr(srcfile, '/');
		if (!p) {
			p = strrchr(srcfile, '\\');
		}
		std::string key = std::format("{}:{}:{}", p, func, line);

		// prevent crash in the std::map access code while the DLL or EXE is still initializing OR is far down the exit/termination phase...
		if (!anti_crash_for_MSWin)
			return;

		if (!dict.contains(key))
			dict.insert({key, 0});
		dict[key]++;
	}

} // namespace tesseract


