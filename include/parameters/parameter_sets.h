/*
 * Class definitions of the *_VAR classes for tunable constants.
 *
 * UTF8 detect helper statement: «bloody MSVC»
*/

#ifndef _LIB_PARAMS_VECTOR_SETS_H_
#define _LIB_PARAMS_VECTOR_SETS_H_

#include <parameters/dll_export_helper.h>
#include <parameters/parameter_class_fundamentals.h>

#include <cstdint>
#include <string>
#include <vector>
//#include <array>
#include <unordered_map>
#include <initializer_list>


#include <parameters/sourceref_defstart.h>

namespace parameters {

	class Snapshot;
	class Param;
	using ParamPtr = Param*;
	using ParamRef = Param&;

	// Custom equivalent of std::hash<Param> + std::equal_to<Param> for std::unordered_map<const char *key, Param & value>.
	class PARAMLIB_DLL_API ParamHash
	{
	public:
		// hash:
		std::size_t operator()(const Param& s) const noexcept;
		std::size_t operator()(const char * s) const noexcept;

		// equal_to:
		bool operator()(const Param& lhs, const Param& rhs) const noexcept;
		// equal_to:
		bool operator()(const char * lhs, const char * rhs) const noexcept;
	};

	// --------------------------------------------------------------------------------------------------

	// Custom implementation of class Compare for std::sort.
	class PARAMLIB_DLL_API ParamComparer
	{
	public:
		// compare as a-less-b? for purposes of std::sort et al:
		bool operator()(const Param& lhs, const Param& rhs) const;
		// compare as a-less-b? for purposes of std::sort et al:
		bool operator()(const char * lhs, const char * rhs) const;
	};

	// --------------------------------------------------------------------------------------------------

	// Hash table used internally as a database table, collecting the compiled-in parameter instances.
	// Used to speed up the various `find()` functions, among others.
	typedef std::unordered_map<
		const char * /* key */,
		ParamPtr /* value */,
		ParamHash /* hash value calc */,
		ParamHash /* equality check */
	> ParamsHashTableType;

	// --------------------------------------------------------------------------------------------------

	// A set (vector) of parameters. While this is named *vector* the internal organization
	// is hash table based to provide fast random-access add / remove / find functionality.
	class PARAMLIB_DLL_API ParamsVector {
	protected:
		ParamsHashTableType params_;

		std::string title_;

	public:
		ParamsVector() = delete;
		ParamsVector(const char* title);
		ParamsVector(const char *title, std::initializer_list<ParamPtr> vecs);

		~ParamsVector();

		void add(ParamPtr param_ref);
		void add(ParamRef param_ref);
		void add(std::initializer_list<ParamPtr> vecs);

		void remove(ParamPtr param_ref);
		void remove(ParamRef param_ref);
		void remove(const char *name);

		void add_but_do_not_own(ParamPtr param_ref);
		void add_but_do_not_own(ParamRef param_ref);
		void add_but_do_not_own(std::initializer_list<ParamPtr> vecs);

		const char* title() const;
		void change_title(const char* title);

		ParamPtr find(
			const char *name,
			ParamType accepted_types_mask
		) const;

		template <ParamDerivativeType T>
		auto find(
			const char *name
		) const -> T::ClassPtr {
			if constexpr (T::TypeId == UNKNOWN_PARAM) {
				return static_cast<ParamPtr>(find(name, ANY_TYPE_PARAM)); // Param baseclass and all derivatives
			}
			else {
				return static_cast<T::ClassPtr>(find(name, T::TypeId));
			}
		}

		struct matcher {
			virtual ~matcher() = default;

			virtual bool match_one_f(const char *key, ParamPtr value);
		};

		std::vector<ParamPtr> find_all(
			matcher &matcher_cb,
			ParamType accepted_types_mask = ANY_TYPE_PARAM
		) const;

		template <ParamDerivativeType T>
		auto find_all(
			matcher &matcher_cb
		) const {
			if constexpr (T::TypeId == UNKNOWN_PARAM) {
				return static_cast<std::vector<ParamPtr>>(find_all(matcher_cb, ANY_TYPE_PARAM)); // Param baseclass and all derivatives
			} else {
				return static_cast<std::vector<T::ClassPtr>>(find_all(matcher_cb, T::TypeId));
			}
		}

		std::vector<ParamPtr> as_list(
			ParamType accepted_types_mask = ANY_TYPE_PARAM
		) const;

		friend class ParamsVectorSet;
		friend class Snapshot;
	};

	// --------------------------------------------------------------------------------------------------

	// an (ad-hoc?) collection of ParamsVector instances.
	class PARAMLIB_DLL_API ParamsVectorSet final {
	private:
		std::vector<ParamsVector *> collection_;

	public:
		ParamsVectorSet();
		ParamsVectorSet(std::initializer_list<ParamsVector *> vecs);
		//ParamsVectorSet(std::initializer_list<ParamsVector &> vecs); -- implementing this one produces error C2528: 'abstract declarator': you cannot create a pointer to a reference
		//ParamsVectorSet(std::array<ParamsVector &> vecs);
		//ParamsVectorSet(std::vector<ParamsVector &> vecs);

		~ParamsVectorSet();

		void add(ParamsVector &vec_ref);
		void add(ParamsVector *vec_ref);
		void add(std::initializer_list<ParamsVector *> vecs);
		//void add(std::initializer_list<ParamsVector &> vecs); -- implementing this one produces error C2528: 'abstract declarator': you cannot create a pointer to a reference
		//void add(std::array<ParamsVector &> vecs);
		//void add(std::vector<ParamsVector &> vecs);

		void add(const ParamsVectorSet &vecset_ref);
		void add(const ParamsVectorSet *vecset_ref);

		const std::vector<ParamsVector *> &get() const;

		ParamPtr find(
			const char *name,
			ParamType accepted_types_mask
		) const;

		template <ParamDerivativeType T>
		auto find(
			const char *name
		) const -> T::ClassPtr {
			if constexpr (T::TypeId == UNKNOWN_PARAM) {
				return static_cast<ParamPtr>(find(name, ANY_TYPE_PARAM));		// Param baseclass and all derivatives
			} else {
				return static_cast<T::ClassPtr>(find(name, T::TypeId));
			}
		}

		struct matcher {
			virtual ~matcher() = default;

			virtual bool match_one_f(const char *key, ParamPtr value);
		};

		std::vector<ParamPtr> find_all(
			matcher &matcher_cb,
			ParamType accepted_types_mask = ANY_TYPE_PARAM
		) const;

		template <ParamDerivativeType T>
		auto find_all(
			matcher &matcher_cb
		) const {
			if constexpr (T::TypeId == UNKNOWN_PARAM) {
				return static_cast<std::vector<ParamPtr>>(find_all(matcher_cb, ANY_TYPE_PARAM)); // Param baseclass and all derivatives
			} else {
				return static_cast<std::vector<T::ClassPtr>>(find_all(matcher_cb, T::TypeId));
			}
		}

		std::vector<ParamPtr> as_list(
			ParamType accepted_types_mask = ANY_TYPE_PARAM
		) const;

		ParamsVector flattened_copy(ParamType accepted_types_mask = ANY_TYPE_PARAM) const;

	public:
		friend class Snapshot;
	};

	// --------------------------------------------------------------------------------------------------

	// dynamic casts of generic ParamPtr to specific Param Type Class instance.
	// MAY or MAY NOT perform type conversion, depending on the incoming Param type.
	//
	// Return NULL when cast/conversion failed.

	template <ParamDerivativeType T>
	T *cast_as(ParamPtr param);

	template <ParamDerivativeType T>
	const T *cast_as(const ParamPtr param);

	template <ParamDerivativeType T>
	bool copy(T &&target, const ParamPtr param);

} // namespace 

// --------------------------------------------------------------------------------------------------

// remove the macros to help set up the member prototypes

#include <parameters/sourceref_defend.h>

#endif
