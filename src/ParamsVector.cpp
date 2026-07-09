
#include <parameters/parameters.h>

#include "internal_helpers.hpp"


namespace parameters {

#ifndef NDEBUG
	static inline void check_and_report_name_collisions(const char *name, const ParamsHashTableType &table) {
		if (table.contains(name)) {
			std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'", Utilities::GetApplicationName(), name, name);
			throw std::logic_error(s);
		}
	}
	static inline void check_and_report_name_collisions(const char *name, std::vector<ParamPtr> &table) {
		for (Param *p : table) {
			if (ParamHash()(p->name_str(), name)) {
				std::string s = fmt::format("{} param name '{}' collision: double definition of param '{}'", Utilities::GetApplicationName(), name, name);
				throw std::logic_error(s);
			}
		}
	}
#else
#define check_and_report_name_collisions(name, table)     ((void)0)
#endif

	static inline ParamPtr mark_as_not_owned(ParamPtr param) {
		intptr_t v = (intptr_t)(param);   // must use C-style type cast
		v |= 0x0001;
		param = (ParamPtr)(v);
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


	//////////////////////////////////////////////////////////////////////////////////////////////////////////
	//
	// ParamsVector
	//
	//////////////////////////////////////////////////////////////////////////////////////////////////////////

	ParamsVector::~ParamsVector() {
		// we are the owner of all these Param instances, so we should destroy them here!
		for (auto i : params_) {
			ParamPtr p = i.second;
			if (param_is_marked_as_owned(p)) {
				delete p;
			}
		}
		params_.clear();
	}

	ParamsVector::ParamsVector(const char *title):
		title_(title)
	{
		params_.reserve(256);
	}

	// Note: std::initializer_list<ParamRef> causes compiler errors: error C2528: 'abstract declarator': you cannot create a pointer to a reference 
	// See also: https://skycoders.wordpress.com/2014/06/08/in-c-pointer-to-reference-is-illegal/
	// hence this is a bug:
	//   ParamsVector::ParamsVector(const char *title, std::initializer_list<ParamRef> vecs) : ......

	ParamsVector::ParamsVector(const char *title, std::initializer_list<ParamPtr> vecs):
		title_(title)
	{
		params_.reserve(256);

		for (ParamPtr i : vecs) {
			add(i);
		}
	}

	ParamsVector::ParamsVector(internal::DummyForDllCrossBoundaryImport dummy):
		title_("import_dummy")
	{
		LIBPRMTR_DBG_HIT();
#if 0
		throw new std::exception("" __FUNCTION__ " dummy DLL boundary crossing import constructor should never execute...");
#endif
	}

	void ParamsVector::add(ParamPtr param_ref) {
		check_and_report_name_collisions(param_ref->name_str(), params_);
		params_.insert({param_ref->name_str(), param_ref});
	}

	void ParamsVector::add(Param &param_ref) {
		add(&param_ref);
	}

	void ParamsVector::add(std::initializer_list<ParamPtr> vecs) {
		for (ParamPtr i : vecs) {
			add(i);
		}
	}

	void ParamsVector::add_but_do_not_own(ParamPtr param_ref) {
		check_and_report_name_collisions(param_ref->name_str(), params_);

		//
		// HACK: we mark a Param as NOT-OWNED by flipping it LSBit.
		// This saves us storing an extra `bool` in each hashtable slot
		// and 'thanks' to alignment, that would otherwise have meant
		// TWICE the storage cost, as that `bool` would have been padded
		// to object pointer size.
		//
		// We can get away with this bit-flipping trick, because we know that:
		// 1. the hashtable will store Param-type object pointers, which will
		//    be aligned to the 32/64 bit boundary, hence the 2 LSBits are
		//    available on all regular hardware.
		// 2. The hashtable is located in private storage and any access of
		//    the stored Param pointers is through our control, hence we can
		//    guarantee to 'strip' the bit-flip pointer 'dirtying' before any
		//    actual use in the application's C++ code.
		//
		// Of course this comes at the cost of having to use a couple of nasty
		// back-and-forth type-casting inline functions, but the compiler
		// should be smart enough to optimize that cruft and make it a couple
		// of simple bit-ops on an address/index register (depending on your
		// CPU hardware).
		//
		params_.insert({param_ref->name_str(), mark_as_not_owned(param_ref)});
	}

	void ParamsVector::add_but_do_not_own(Param &param_ref) {
		add(&param_ref);
	}

	void ParamsVector::add_but_do_not_own(std::initializer_list<ParamPtr> vecs) {
		for (ParamPtr i : vecs) {
			add(i);
		}
	}

	void ParamsVector::remove(const char *name) {
		if (!name || !*name)
			return;
#if 0
		params_.erase(name);
#else
		auto pm = params_.extract(name);	// this unlinks the stored element, if any, from the hash table.
		if (!pm.empty()) {
			ParamPtr p = pm.mapped();
			if (param_is_marked_as_owned(p)) {
				delete p;
			}
		}
#endif
	}

	void ParamsVector::remove(ParamPtr param_ref) {
		remove(param_ref->name_str());
	}

	void ParamsVector::remove(ParamRef param_ref) {
		remove(&param_ref);
	}


	Param *ParamsVector::find(
		const char *name,
		ParamType accepted_types_mask
	) const {
		auto l = params_.find(name);
		if (l != params_.end()) {
			ParamPtr p = strip_off_owner_mark((*l).second);
			if ((p->type() & accepted_types_mask) != 0) {
				return p;
			}
		}
		return nullptr;
	}

	template <>
	Param* ParamsVector::find<Param>(
		const char* name
	) const {
		return find(name, ANY_TYPE_PARAM);
	}

	std::vector<ParamPtr> ParamsVector::find_all(
		ParamsVector::matcher &matcher,
		ParamType accepted_types_mask
	) const {
		std::vector<ParamPtr> lst;
		for (auto i : params_) {
			ParamPtr p = strip_off_owner_mark(i.second);
			if ((p->type() & accepted_types_mask) != 0) {
				if (matcher.match_one_f(i.first, p)) {
					lst.push_back(p);
				}
			}
		}
		return lst;
	}

	std::vector<ParamPtr> ParamsVector::as_list(
		ParamType accepted_types_mask
	) const {
		std::vector<ParamPtr> lst;
		for (auto i : params_) {
			ParamPtr p = strip_off_owner_mark(i.second);
			if ((p->type() & accepted_types_mask) != 0) {
				lst.push_back(p);
			}
		}
		return lst;
	}

	const char* ParamsVector::title() const {
		return title_.c_str();
	}
	void ParamsVector::change_title(const char* title) {
		title_ = title ? title : "";
	}

} // namespace tesseract
