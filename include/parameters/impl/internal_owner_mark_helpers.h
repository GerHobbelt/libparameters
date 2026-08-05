
#ifndef _LIB_PARAMS_IMPL_OWNER_MARK_HELPERS_H_
#define _LIB_PARAMS_IMPL_OWNER_MARK_HELPERS_H_

#include <parameters/dll_export_helper.h>
#include <parameters/parameter_class_fundamentals.h>

#include <cassert>
#include <cstdint>
#include <string>

namespace parameters {

	static inline ParamPtr mark_as_NOT_owned(ParamPtr param) {
		intptr_t v = (intptr_t)(param);   // must use C-style type cast
		v |= 0x0001;
		param = (ParamPtr)(v);
		return param;
	}

	static inline ParamPtr mark_as_owned(ParamPtr param) {
		return param;
	}

	static inline bool param_is_marked_as_owned(ParamPtr param) {
		intptr_t v = (intptr_t)(param);   // must use C-style type cast
		return (v & 0x0001) == 0;
	}

	static inline ParamPtr strip_off_owner_mark(ParamPtr param) {
		intptr_t v = (intptr_t)(param);   // must use C-style type cast
		v &= ~0x0001;
		param = (ParamPtr)(v);
		return param;
	}

}   // namespace

#endif
