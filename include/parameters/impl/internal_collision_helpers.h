
#ifndef _LIB_PARAMS_IMPL_COLLISION_HELPERS_H_
#define _LIB_PARAMS_IMPL_COLLISION_HELPERS_H_

#include <parameters/dll_export_helper.h>
#include <parameters/impl/internal_owner_mark_helpers.h>

#include <cassert>
#include <cstdint>
#include <string>

namespace parameters {

#ifndef NDEBUG
	static inline void check_and_report_name_collisions(const char *name, const ParamsHashTableType &table) {
		if (auto hit = table.find(name); hit != table.cend()) {
			ParamPtr p = hit->second;
			const Param& var = *strip_off_owner_mark(p);
			std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'; first one is: {:q:{var: %F, type: %T, comment: %C}}", AppUtilities::GetApplicationName(), name, name, var);
			throw std::logic_error(s);
		}
	}
	static inline void check_and_report_name_collisions(const char *name, std::vector<ParamPtr> &table) {
		for (Param *p : table) {
			if (ParamHash()(p->name_str(), name)) {
				const Param& var = *strip_off_owner_mark(p);
				std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'; first one is: {:q:{var: %F, type: %T, comment: %C}}", AppUtilities::GetApplicationName(), name, name, var);
				throw std::logic_error(s);
			}
		}
	}
#else
#define check_and_report_name_collisions(name, table)     ((void)0)
#endif

}   // namespace

#endif
