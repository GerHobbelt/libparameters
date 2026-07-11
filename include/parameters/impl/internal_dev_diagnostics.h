
#ifndef _LIB_PARAMS_IMPL_HELPERS_DEV_DIAGNOSTICS_H_
#define _LIB_PARAMS_IMPL_HELPERS_DEV_DIAGNOSTICS_H_

#include <parameters/dll_export_helper.h>

#include <cassert>
#include <cstdint>
#include <string>

#if 0

#include <stdnoreturn.h>

#if !defined(noreturn)
#  if defined(__has_cpp_attribute) 
#    if __has_cpp_attribute(noreturn)
#      define noreturn [[noreturn]]
#    endif
#  endif
#endif
#if !defined(noreturn)
#  if defined(_MSC_VER)
#    define noreturn __declspec(noreturn)
#  elif defined(__GNUC__) || defined(__CODEGEARC__) && defined(__clang__)
#    define noreturn __attribute__ ((__noreturn__))
#  else
#    error  "Your compiler is either not configured to compile C++/11 (or later) or is too old and lacking modern features, like the noreturn attribute."
#  endif
#endif

#endif

#if 1 || defined(TEST_COMPILER_BEHAVIOUR) && (TEST_COMPILER_BEHAVIOUR != 0)

#define LIBPRMTR_DBG_HIT(...)			parameters::log_dbg_hit(__LINE__, __FUNCTION__, __FILE__ __VA_OPT__(,) __VA_ARGS__)

namespace parameters {

	void log_dbg_hit(int line, const char *func, const char *srcfile);
	void log_dbg_hit(int line, const char *func, const char *srcfile, const char *message);

}   // namespace

#else

#define LIBPRMTR_DBG_HIT(...)			((void)0)

#endif // TEST_COMPILER_BEHAVIOUR      

namespace parameters {

#if !defined(LIBPARAM_DEMO_COLLISION_HANDLING)
	[[noreturn]] void throw_logic_error(const std::string &message);
	[[noreturn]] void throw_logic_error(const char *message);
#else
	/* [[noreturn]] */ void throw_logic_error(const std::string &message);
	/* [[noreturn]] */ void throw_logic_error(const char *message);
#endif

	void diagnostics_trace(const std::string &msg);
	void diagnostics_trace(const char *msg);

	void diagnostics_error(const std::string &msg);
	void diagnostics_error(const char *msg);
	
}

#endif
