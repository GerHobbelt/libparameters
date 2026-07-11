
#ifndef _LIB_PARAMS_IMPL_COLLISION_HELPERS_H_
#define _LIB_PARAMS_IMPL_COLLISION_HELPERS_H_

#include <parameters/dll_export_helper.h>
#include <parameters/impl/internal_owner_mark_helpers.h>
#include <parameters/parameter_sets.h>

#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

namespace parameters {

#ifndef NDEBUG
	PARAMLIB_DLL_API void check_and_report_name_collisions(const char *name, const ParamsHashTableType &table);
	PARAMLIB_DLL_API void check_and_report_name_collisions(const char *name, std::vector<ParamPtr> &table);
#else
#define check_and_report_name_collisions(name, table)     ((void)0)
#endif

}   // namespace

#endif
