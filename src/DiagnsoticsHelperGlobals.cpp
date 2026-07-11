
#include <parameters/parameters.h>

#include "internal_helpers.hpp"

#include <format>
#include <iostream>

namespace parameters {

	void diagnostics_trace(const std::string &msg) {
		// TODO
		std::cerr << msg << "\n";
	}
	void diagnostics_trace(const char *msg) {
		// TODO
		std::cerr << msg << "\n";
	}

	void diagnostics_error(const std::string &msg) {
		// TODO
		std::cerr << msg << "\n";
	}
	void diagnostics_error(const char *msg) {
		// TODO
		std::cerr << msg << "\n";
	}

#ifndef LIBPARAM_DEMO_COLLISION_HANDLING
	[[noreturn]] void throw_logic_error(const std::string &message) {
		throw std::logic_error(message);
		// MSVC apparently has the unsavory habit of resolving any unhandled exception (like the one above)
		// during application code startup/init phase (i.e. *way* before `main()` is invoked, e.g. while
		// you're busy initializing global variable instances) as a simple unresolved->continue-where-we-left-off
		// which is begging for spurious errors downrange.
		//
		// So we 'catch' that scenario right here and barf a big hairball, before leaving the building. ;-)
		std::cerr << "Fatal (unhandled) exception during app init/exit phase: " << message << "\n";
		std::cerr.flush();
		std::cout.flush();
		exit(666);
	}
	[[noreturn]] void throw_logic_error(const char *message) {
		throw_logic_error(std::string(message));
	}
#endif // LIBPARAM_DEMO_COLLISION_HANDLING

} // namespace tesseract


