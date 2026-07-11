
#include <parameters/dll_export_helper.h>
#include <parameters/parameters.h>

#include "internal_helpers.hpp"

#include <cassert>
#include <cstdint>
#include <string>
#include <vector>

#if defined(BUILDING_LIBPARAMETERS)

namespace parameters {

#ifndef NDEBUG
	PARAMLIB_DLL_API void check_and_report_name_collisions(const char *name, const ParamsHashTableType &table) {
		if (auto hit = table.find(name); hit != table.cend()) {
			ParamPtr p = hit->second;
			const Param& var = *strip_off_owner_mark(p);
			std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'; first one is: {:q:{var: %F, type: %T, comment: %C}}", AppUtilities::GetApplicationName(), name, name, var);
			throw_logic_error(s);
		}
	}
	PARAMLIB_DLL_API void check_and_report_name_collisions(const char *name, std::vector<ParamPtr> &table) {
		for (Param *p : table) {
			if (ParamHash()(p->name_str(), name)) {
				const Param& var = *strip_off_owner_mark(p);
				std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'; first one is: {:q:{var: %F, type: %T, comment: %C}}", AppUtilities::GetApplicationName(), name, name, var);
				throw_logic_error(s);
			}
		}
	}
#endif

}   // namespace

#endif

