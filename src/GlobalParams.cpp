
#include <parameters/parameters.h>

#include "internal_helpers.hpp"


namespace parameters {

#if defined(BUILDING_LIBPARAMETERS)

	ParamsVector &GlobalParams(void) {
		static ParamsVector global_params("global"); // static auto-inits at startup
		return global_params;
	}

#endif

} // namespace tesseract
