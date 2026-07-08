
#ifndef _LIB_PARAMS_IMPL_HELPERS_DEV_DIAGNOSTICS_H_
#define _LIB_PARAMS_IMPL_HELPERS_DEV_DIAGNOSTICS_H_

#include <parameters/dll_export_helper.h>

#include <cassert>
#include <cstdint>
#include <string>

#if 1 || defined(TEST_COMPILER_BEHAVIOUR) && (TEST_COMPILER_BEHAVIOUR != 0)

#define LIBPRMTR_DBG_HIT(...)			parameters::log_dbg_hit(__LINE__, __FUNCTION__, __FILE__ __VA_OPT__(,) __VA_ARGS__)

namespace parameters {

	void log_dbg_hit(int line, const char *func, const char *srcfile);
	void log_dbg_hit(int line, const char *func, const char *srcfile, const char *message);

}   // namespace

#else

#define LIBPRMTR_DBG_HIT(...)			((void)0)

#endif // TEST_COMPILER_BEHAVIOUR      


#endif
