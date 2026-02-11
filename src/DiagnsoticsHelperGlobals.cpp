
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

} // namespace tesseract


